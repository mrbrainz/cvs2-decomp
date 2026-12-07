package main

import (
	"bytes"
	"crypto/sha1"
	"crypto/sha256"
	"encoding/binary"
	"encoding/hex"
	"image/png"
	"testing"
)

func TestMelt(t *testing.T) {
	// Flag 0x8000: bit 15 = 1 (token), rest unused after end marker.
	// Token 1: off=0, n=3 -> 3 zero words (0x1800)
	// Flag 0x2000: bit 15 = 0 (lit), bit 14 = 0 (lit), bit 13 = 1 (backref off=1, n=2 -> 0x1001), bit 12 = 1 (end 0x0000)
	var src []byte
	addU16 := func(v uint16) {
		var b [2]byte
		binary.LittleEndian.PutUint16(b[:], v)
		src = append(src, b[:]...)
	}
	// flag: bit 15=0 (lit 0x1122), bit 14=1 (zero n=2: off=0,n=2 -> 0x1000),
	// bit 13=1 (copy off=2,n=2 -> 0x1002), bit 12=1 (end 0x0000)
	// 0b0111_0000_0000_0000 = 0x7000
	addU16(0x7000)
	addU16(0x1122)
	addU16(0x1000)
	addU16(0x1002)
	addU16(0x0000)
	addU16(0x0000)

	got, err := melt(src, 1024)
	if err != nil {
		t.Fatalf("melt failed: %v", err)
	}
	want := []byte{0x22, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
	if !bytes.Equal(got, want) {
		t.Fatalf("melt = %x, want %x", got, want)
	}
	if _, err := melt([]byte{0x00, 0x80, 0x01, 0x08}, 1024); err == nil {
		t.Fatal("expected error for invalid back-reference")
	}
}

func TestCueDataFile(t *testing.T) {
	cue := []byte("FILE \"Capcom vs SNK 2 (USA).bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n")
	got, err := cueDataFile(cue)
	if err != nil || got != "Capcom vs SNK 2 (USA).bin" {
		t.Fatalf("cueDataFile = %q, %v", got, err)
	}
	if _, err := cueDataFile([]byte("FILE \"a.bin\" BINARY\n  TRACK 01 AUDIO\n")); err == nil {
		t.Fatal("expected error for audio-only cue")
	}
}

func TestLZ4Block(t *testing.T) {
	// 4 literals "abcd", then match off=4, ml=4 (token: 4<<4 | 0 = 0x40, off=4)
	src := []byte{0x40, 'a', 'b', 'c', 'd', 0x04, 0x00}
	dst := make([]byte, 8)
	n, err := lz4Block(src, dst)
	if err != nil || n != 8 || string(dst) != "abcdabcd" {
		t.Fatalf("lz4Block = %q (%d), %v", dst[:n], n, err)
	}
}

func TestImgAndPNG(t *testing.T) {
	a := fromRGBA(2, 2, []byte{
		255, 0, 0, 255, 0, 255, 0, 255,
		0, 0, 255, 255, 255, 255, 255, 128,
	})
	b := fromRGBA(2, 2, []byte{
		10, 20, 30, 255, 40, 50, 60, 255,
		70, 80, 90, 255, 100, 110, 120, 255,
	})
	stitched := a.hstack(b)
	if stitched.w != 4 || stitched.h != 2 {
		t.Fatalf("hstack size = %dx%d", stitched.w, stitched.h)
	}
	resized := stitched.resize(2, 2)
	raw := resized.png()
	dec, err := png.Decode(bytes.NewReader(raw))
	if err != nil {
		t.Fatalf("png.Decode failed: %v", err)
	}
	if dec.Bounds().Dx() != 2 || dec.Bounds().Dy() != 2 {
		t.Fatalf("decoded bounds = %v", dec.Bounds())
	}
}

func TestTIM2PSMT8(t *testing.T) {
	// Minimal 2x2 PSMT8 TIM2 with 256-entry 32-bit CLUT (CSM1 swapped)
	d := make([]byte, 16+48+4+256*4)
	copy(d, "TIM2")
	d[4] = 4 // version
	p := 16
	binary.LittleEndian.PutUint32(d[p+0:], uint32(48+4+256*4))
	binary.LittleEndian.PutUint32(d[p+4:], 256*4)
	binary.LittleEndian.PutUint32(d[p+8:], 4)
	binary.LittleEndian.PutUint16(d[p+12:], 48)
	binary.LittleEndian.PutUint16(d[p+14:], 256)
	d[p+18] = 3 // 32-bit CLUT, CSM1 (bit 7 = 0)
	d[p+19] = 5 // PSMT8
	binary.LittleEndian.PutUint16(d[p+20:], 2)
	binary.LittleEndian.PutUint16(d[p+22:], 2)
	// pixels: 0, 8, 16, 24
	imgOff := p + 48
	d[imgOff+0], d[imgOff+1], d[imgOff+2], d[imgOff+3] = 0, 8, 16, 24
	clutOff := imgOff + 4
	// After CSM1 swap, index 8 reads raw[16], index 16 reads raw[8]
	copy(d[clutOff+16*4:], []byte{10, 20, 30, 0x80})
	copy(d[clutOff+8*4:], []byte{40, 50, 60, 0x80})

	m, err := tim2(d, 0)
	if err != nil {
		t.Fatalf("tim2 failed: %v", err)
	}
	rgba := m.rgba()
	if rgba[4] != 10 || rgba[5] != 20 || rgba[6] != 30 || rgba[7] != 255 {
		t.Fatalf("CSM1 pixel 1 = %v", rgba[4:8])
	}
	if rgba[8] != 40 || rgba[9] != 50 || rgba[10] != 60 || rgba[11] != 255 {
		t.Fatalf("CSM1 pixel 2 = %v", rgba[8:12])
	}
}

func TestPBPSectionsAndConstants(t *testing.T) {
	// Verify SLUS-20246 hash constants are valid hex strings of the expected lengths
	if b, err := hex.DecodeString(slusSHA1); err != nil || len(b) != sha1.Size {
		t.Fatalf("bad slusSHA1: %v", err)
	}
	if b, err := hex.DecodeString(slusSHA256); err != nil || len(b) != sha256.Size {
		t.Fatalf("bad slusSHA256: %v", err)
	}

	pbp := make([]byte, 48)
	copy(pbp, "\x00PBP\x00\x00\x01\x00")
	for i := 0; i < 8; i++ {
		binary.LittleEndian.PutUint32(pbp[8+4*i:], 40+uint32(i))
	}
	secs, err := pbpSections(pbp)
	if err != nil {
		t.Fatalf("pbpSections failed: %v", err)
	}
	if len(secs[0]) != 1 || len(secs[7]) != 1 {
		t.Fatalf("unexpected section lengths: %d, %d", len(secs[0]), len(secs[7]))
	}
}
