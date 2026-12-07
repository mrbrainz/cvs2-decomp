package main

// XMB art: a Go copy of port/psp/tools/xmb_art.py. The float maths follows
// the Python step by step (float64(...) around products stops FMA fusion) so
// the pixels match.

import (
	"bytes"
	"compress/zlib"
	"encoding/binary"
	"hash/crc32"
	"math"
)

const (
	afs02ArtEntry = 266
	tim2OffLeft   = 0x00040
	tim2OffRight  = 0x10540
	tim2OffLogo   = 0x20A40
)

type img struct {
	w, h int
	px   [][4]float64 // premultiplied r, g, b; a in 0..255
}

func newImg(w, h int) *img { return &img{w, h, make([][4]float64, w*h)} }

func fromRGBA(w, h int, rgba []byte) *img {
	m := newImg(w, h)
	for i := range m.px {
		a := float64(rgba[4*i+3]) / 255.0
		m.px[i] = [4]float64{
			float64(float64(rgba[4*i]) * a),
			float64(float64(rgba[4*i+1]) * a),
			float64(float64(rgba[4*i+2]) * a),
			float64(a * 255.0),
		}
	}
	return m
}

func (m *img) crop(x, y, w, h int) *img {
	o := newImg(w, h)
	for j := 0; j < h; j++ {
		copy(o.px[j*w:(j+1)*w], m.px[(y+j)*m.w+x:])
	}
	return o
}

func (m *img) hstack(right *img) *img {
	o := newImg(m.w+right.w, m.h)
	for y := 0; y < m.h; y++ {
		copy(o.px[y*o.w:], m.px[y*m.w:(y+1)*m.w])
		copy(o.px[y*o.w+m.w:], right.px[y*right.w:(y+1)*right.w])
	}
	return o
}

func (m *img) resize(w, h int) *img { return m.axis(w, true).axis(h, false) }

type tap struct {
	k  int
	wt float64
}

// makeTaps: per output pixel, the source pixels and normalised weights.
func makeTaps(src, n int) [][]tap {
	scale := float64(src) / float64(n)
	sup := math.Max(scale, 1.0)
	taps := make([][]tap, n)
	for o := 0; o < n; o++ {
		c := float64((float64(o) + 0.5) * scale)
		lo, hi := int(c-sup), int(c+sup)+1
		if lo < 0 {
			lo = 0
		}
		if hi > src {
			hi = src
		}
		var ws []tap
		var sum pySum
		for k := lo; k < hi; k++ {
			wt := math.Max(0.0, 1-math.Abs((float64(k)+0.5-c)/sup))
			ws = append(ws, tap{k, wt})
			sum.add(wt)
		}
		t := sum.result()
		if t == 0 {
			t = 1.0
		}
		for _, x := range ws {
			if x.wt != 0 {
				taps[o] = append(taps[o], tap{x.k, x.wt / t})
			}
		}
	}
	return taps
}

func (m *img) axis(n int, horiz bool) *img {
	src := m.h
	if horiz {
		src = m.w
	}
	taps := makeTaps(src, n)
	ow, oh := m.w, n
	if horiz {
		ow, oh = n, m.h
	}
	out := newImg(ow, oh)
	for y := 0; y < oh; y++ {
		for x := 0; x < ow; x++ {
			acc := &out.px[y*ow+x]
			idx := y
			if horiz {
				idx = x
			}
			for _, tp := range taps[idx] {
				var s [4]float64
				if horiz {
					s = m.px[y*m.w+tp.k]
				} else {
					s = m.px[tp.k*m.w+x]
				}
				for c := 0; c < 4; c++ {
					acc[c] += float64(s[c] * tp.wt)
				}
			}
		}
	}
	return out
}

// pySum is CPython 3.12+ sum() over floats (Neumaier compensated).
type pySum struct{ f, c float64 }

func (s *pySum) add(x float64) {
	t := s.f + x
	if math.Abs(s.f) >= math.Abs(x) {
		s.c += (s.f - t) + x
	} else {
		s.c += (x - t) + s.f
	}
	s.f = t
}

func (s *pySum) result() float64 {
	if s.c != 0 && !math.IsInf(s.c, 0) && !math.IsNaN(s.c) {
		return s.f + s.c
	}
	return s.f
}

func clamp8(v float64) uint8 {
	r := math.RoundToEven(v)
	if r < 0 {
		return 0
	}
	if r > 255 {
		return 255
	}
	return uint8(r)
}

func (m *img) rgba() []byte {
	out := make([]byte, len(m.px)*4)
	for i, p := range m.px {
		f := 0.0
		if p[3] > 0 {
			f = 255.0 / p[3]
		}
		out[4*i] = clamp8(float64(p[0] * f))
		out[4*i+1] = clamp8(float64(p[1] * f))
		out[4*i+2] = clamp8(float64(p[2] * f))
		out[4*i+3] = clamp8(p[3])
	}
	return out
}

func pngChunk(typ string, data []byte) []byte {
	var b bytes.Buffer
	binary.Write(&b, binary.BigEndian, uint32(len(data)))
	b.WriteString(typ)
	b.Write(data)
	h := crc32.NewIEEE()
	h.Write([]byte(typ))
	h.Write(data)
	binary.Write(&b, binary.BigEndian, h.Sum32())
	return b.Bytes()
}

func (m *img) png() []byte {
	rgba := m.rgba()
	stride := m.w * 4
	raw := make([]byte, 0, m.h*(1+stride))
	for y := 0; y < m.h; y++ {
		raw = append(raw, 0)
		raw = append(raw, rgba[y*stride:(y+1)*stride]...)
	}
	var zbuf bytes.Buffer
	zw, _ := zlib.NewWriterLevel(&zbuf, 6)
	zw.Write(raw)
	zw.Close()

	var ihdr [13]byte
	binary.BigEndian.PutUint32(ihdr[0:], uint32(m.w))
	binary.BigEndian.PutUint32(ihdr[4:], uint32(m.h))
	ihdr[8] = 8 // bit depth
	ihdr[9] = 6 // RGBA
	// compression=0, filter=0, interlace=0

	var out bytes.Buffer
	out.WriteString("\x89PNG\r\n\x1a\n")
	out.Write(pngChunk("IHDR", ihdr[:]))
	out.Write(pngChunk("IDAT", zbuf.Bytes()))
	out.Write(pngChunk("IEND", nil))
	return out.Bytes()
}

// xmbArt returns ICON0.PNG (144x80) and PIC1.PNG (480x272) from AFS02 entry 266.
func xmbArt(a *afs) (icon0, pic1 []byte, err error) {
	compressed, err := a.readEntry(afs02ArtEntry)
	if err != nil {
		return nil, nil, err
	}
	limit := 16 * len(compressed)
	if limit < 8<<20 {
		limit = 8 << 20
	}
	archive, err := melt(compressed, limit)
	if err != nil {
		return nil, nil, err
	}
	logo, err := tim2(archive, tim2OffLogo)
	if err != nil {
		return nil, nil, err
	}
	icon := logo.crop(20, 128, 228, 128).resize(144, 80)

	left, err := tim2(archive, tim2OffLeft)
	if err != nil {
		return nil, nil, err
	}
	right, err := tim2(archive, tim2OffRight)
	if err != nil {
		return nil, nil, err
	}
	pic1Img := left.hstack(right).resize(544, 272).crop(32, 0, 480, 272)
	return icon.png(), pic1Img.png(), nil
}
