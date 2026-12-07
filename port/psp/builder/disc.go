package main

// ISO9660, AFS, Meltw (LZ16) and TIM2 readers: Go copies of
// port/psp/pack/psp_pack.py, tools/melt.py, and tools/tex.py.

import (
	"encoding/binary"
	"fmt"
	"io"
	"strings"
)

const sector = 2048

type extent struct{ lba, size uint32 }

type iso struct {
	f     source
	files map[string]extent
}

func openISO(path string) (*iso, error) {
	f, err := openImage(path)
	if err != nil {
		return nil, err
	}
	d := &iso{f: f, files: map[string]extent{}}
	pvd, err := d.sectors(16, 1)
	if err != nil || string(pvd[1:6]) != "CD001" {
		f.Close()
		return nil, errNotISO
	}
	root := pvd[156 : 156+34]
	if err := d.walk(le32(root, 2), le32(root, 10), "", 0); err != nil {
		f.Close()
		return nil, err
	}
	return d, nil
}

func (d *iso) sectors(lba, n uint32) ([]byte, error) {
	b := make([]byte, int(n)*sector)
	_, err := d.f.ReadAt(b, int64(lba)*sector)
	if err == io.EOF {
		err = nil
	}
	return b, err
}

func (d *iso) walk(lba, size uint32, prefix string, depth int) error {
	if depth > 8 {
		return nil
	}
	data, err := d.sectors(lba, (size+sector-1)/sector)
	if err != nil {
		return err
	}
	for p := 0; p < len(data); {
		ln := int(data[p])
		if ln == 0 {
			p = (p/sector + 1) * sector
			continue
		}
		if p+33 > len(data) {
			break
		}
		ext, sz, flags, nl := le32(data, p+2), le32(data, p+10), data[p+25], int(data[p+32])
		if p+33+nl > len(data) {
			break
		}
		name := data[p+33 : p+33+nl]
		p += ln
		if nl == 1 && (name[0] == 0 || name[0] == 1) {
			continue
		}
		full := prefix + "/" + strings.SplitN(string(name), ";", 2)[0]
		if flags&2 != 0 {
			if err := d.walk(ext, sz, full, depth+1); err != nil {
				return err
			}
		} else {
			d.files[strings.ToUpper(full)] = extent{ext, sz}
		}
	}
	return nil
}

func (d *iso) read(path string, off, size int64) ([]byte, error) {
	e, ok := d.files[strings.ToUpper(path)]
	if !ok {
		return nil, fmt.Errorf("no %s on the disc", path)
	}
	if size < 0 {
		size = int64(e.size) - off
	}
	b := make([]byte, size)
	_, err := d.f.ReadAt(b, int64(e.lba)*sector+off)
	return b, err
}

type afsEntry struct {
	off, size uint32
}

type afs struct {
	d       *iso
	path    string
	entries []afsEntry
}

func openAFS(d *iso, ptid int) (*afs, error) {
	a := &afs{d: d, path: fmt.Sprintf("/PS2/AFS%02d.AFS", ptid)}
	hdr, err := d.read(a.path, 0, 8)
	if err != nil {
		return nil, err
	}
	if string(hdr[:4]) != "AFS\x00" {
		return nil, fmt.Errorf("%s: bad AFS header", a.path)
	}
	n := int(le32(hdr, 4))
	tab, err := d.read(a.path, 8, int64(8*n))
	if err != nil {
		return nil, err
	}
	a.entries = make([]afsEntry, n)
	for i := 0; i < n; i++ {
		a.entries[i] = afsEntry{off: le32(tab, 8*i), size: le32(tab, 8*i+4)}
	}
	return a, nil
}

func (a *afs) readEntry(idx int) ([]byte, error) {
	if idx < 0 || idx >= len(a.entries) {
		return nil, errBadData
	}
	e := a.entries[idx]
	return a.d.read(a.path, int64(e.off), int64(e.size))
}

// melt decodes Meltw (16-bit-word LZ) data used on packed AFS02 entries.
func melt(src []byte, limit int) ([]byte, error) {
	pos := 0
	nextWord := func() (uint16, error) {
		if pos+2 > len(src) {
			return 0, errBadData
		}
		v := binary.LittleEndian.Uint16(src[pos:])
		pos += 2
		return v, nil
	}
	var out []byte
	var flags, bit uint16
	for {
		if bit == 0 {
			var err error
			flags, err = nextWord()
			if err != nil {
				return nil, err
			}
			bit = 0x8000
		}
		if flags&bit != 0 {
			t, err := nextWord()
			if err != nil {
				return nil, err
			}
			off := int(t & 0x7FF)
			n := int(t >> 11)
			if n == 0 {
				nw, err := nextWord()
				if err != nil {
					return nil, err
				}
				n = int(nw)
			}
			if off == 0 {
				if n == 0 {
					return out, nil
				}
				out = append(out, make([]byte, 2*n)...)
			} else {
				s := len(out) - 2*off
				if s < 0 {
					return nil, errBadData
				}
				if off >= n {
					out = append(out, out[s:s+2*n]...)
				} else {
					for i := 0; i < n; i++ {
						out = append(out, out[s+2*i], out[s+2*i+1])
					}
				}
			}
			if len(out) > limit {
				return nil, errBadData
			}
		} else {
			if pos+2 > len(src) {
				return nil, errBadData
			}
			out = append(out, src[pos], src[pos+1])
			pos += 2
		}
		bit >>= 1
	}
}

func tim2Color(fmt int, b []byte, o int) [4]byte {
	switch fmt {
	case 1, 16:
		v := uint16(b[o]) | uint16(b[o+1])<<8
		a := byte(0)
		if v&0x8000 != 0 {
			a = 255
		}
		return [4]byte{byte((v & 31) * 255 / 31), byte(((v >> 5) & 31) * 255 / 31), byte(((v >> 10) & 31) * 255 / 31), a}
	case 2, 24:
		return [4]byte{b[o], b[o+1], b[o+2], 255}
	}
	a := int(b[o+3]) * 2
	if a > 255 {
		a = 255
	}
	return [4]byte{b[o], b[o+1], b[o+2], byte(a)}
}

// tim2 decodes the first picture of the TIM2 file at base.
func tim2(data []byte, base int) (m *img, err error) {
	defer func() {
		if recover() != nil {
			m, err = nil, errBadData
		}
	}()
	if string(data[base:base+4]) != "TIM2" {
		return nil, errBadData
	}
	p := base + 16
	if data[base+5] != 0 {
		p = base + 128
	}
	imgSize := int(le32(data, p+8))
	hdrSize := int(binary.LittleEndian.Uint16(data[p+12:]))
	clutColors := int(binary.LittleEndian.Uint16(data[p+14:]))
	clutType, imgType := int(data[p+18]), int(data[p+19])
	w, h := int(binary.LittleEndian.Uint16(data[p+20:])), int(binary.LittleEndian.Uint16(data[p+22:]))
	imgOff := p + hdrSize
	clutOff := imgOff + imgSize
	var clut [][4]byte
	if clutColors > 0 {
		ef := clutType & 0x3F
		es := map[int]int{1: 2, 2: 3, 3: 4}[ef]
		if es == 0 {
			es = 4
		}
		nEnt := 256
		if imgType == 4 {
			nEnt = 16
		}
		cnt := clutColors
		if cnt > nEnt {
			cnt = nEnt
		}
		raw := make([][4]byte, nEnt)
		for k := 0; k < cnt; k++ {
			raw[k] = tim2Color(ef, data, clutOff+es*k)
		}
		clut = raw
		if nEnt == 256 && clutType&0x80 == 0 {
			clut = make([][4]byte, 256)
			for k := range clut {
				clut[k] = raw[(k&0xE7)|((k&0x08)<<1)|((k&0x10)>>1)]
			}
		}
	}
	rgba := make([]byte, w*h*4)
	switch imgType {
	case 4, 5:
		for k := 0; k < w*h; k++ {
			var i int
			if imgType == 5 {
				i = int(data[imgOff+k])
			} else if k%2 == 0 {
				i = int(data[imgOff+k/2] & 0xF)
			} else {
				i = int(data[imgOff+k/2] >> 4)
			}
			c := [4]byte{255, 0, 255, 255}
			if i < len(clut) {
				c = clut[i]
			}
			copy(rgba[4*k:], c[:])
		}
	default:
		es := map[int]int{1: 2, 2: 3, 3: 4}[imgType]
		if es == 0 {
			return nil, errBadData
		}
		for k := 0; k < w*h; k++ {
			c := tim2Color(imgType, data, imgOff+es*k)
			copy(rgba[4*k:], c[:])
		}
	}
	return fromRGBA(w, h, rgba), nil
}

func le32(b []byte, o int) uint32 { return binary.LittleEndian.Uint32(b[o:]) }
