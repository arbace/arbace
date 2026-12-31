// sign IN OUT IDENTIFIER ENTITLEMENT...: OUT is IN, an arm64 executable for macOS as Go's linker writes it, signed ad hoc with the entitlements
// given, each true. Go's own signature (cmd/internal/codesign: one code directory, no entitlements) goes. The new one is of our own writing:
// the code directory as Go's has it, with seven special slots, an empty list of requirements, the entitlements as a property list and as DER,
// and an empty place for a certificate's signature. macho.py reads it back by code of its own.
package main

import (
	"crypto/sha256"
	"encoding/binary"
	"fmt"
	"os"
	"slices"
	"strings"
)

var be, le = binary.BigEndian, binary.LittleEndian

const page = 4096

func fail(f string, a ...any) {
	fmt.Fprintf(os.Stderr, "sign: "+f+"\n", a...)
	os.Exit(1)
}

func blob(magic uint32, body []byte) []byte {
	return append(be.AppendUint32(be.AppendUint32(nil, magic), uint32(8+len(body))), body...)
}

// tlv is one DER value.
func tlv(tag byte, body []byte) []byte {
	b := []byte{tag}
	switch n := len(body); {
	case n < 128:
		b = append(b, byte(n))
	case n < 256:
		b = append(b, 0x81, byte(n))
	default:
		b = append(b, 0x82, byte(n>>8), byte(n))
	}
	return append(b, body...)
}

// property is the entitlements as a property list; der the same as DER: [APPLICATION 16] { INTEGER 1, [CONTEXT 16] { SEQUENCE { UTF8String,
// BOOLEAN }... } }, the names in order.
func property(names []string) []byte {
	s := "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" +
		"<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n<plist version=\"1.0\">\n<dict>\n"
	for _, n := range names {
		s += "\t<key>" + n + "</key>\n\t<true/>\n"
	}
	return []byte(s + "</dict>\n</plist>\n")
}

func der(names []string) []byte {
	var d []byte
	for _, n := range names {
		d = append(d, tlv(0x30, append(tlv(0x0c, []byte(n)), 0x01, 0x01, 0xff))...)
	}
	return tlv(0x70, append([]byte{0x02, 0x01, 0x01}, tlv(0xb0, d)...))
}

func main() {
	if len(os.Args) < 5 {
		fail("sign IN OUT IDENTIFIER ENTITLEMENT...")
	}
	in, out, id, names := os.Args[1], os.Args[2], os.Args[3], slices.Sorted(slices.Values(os.Args[4:]))
	for _, n := range names {
		if strings.Trim(n, "abcdefghijklmnopqrstuvwxyz.-") != "" {
			fail("%q is no entitlement's name", n)
		}
	}
	b, err := os.ReadFile(in)
	if err != nil {
		fail("%v", err)
	}
	if len(b) < 32 || le.Uint32(b) != 0xfeedfacf || le.Uint32(b[4:]) != 0x0100000c || le.Uint32(b[12:]) != 2 {
		fail("%s is no arm64 executable for macOS", in)
	}
	text, link, sig := 0, 0, 0
	for i, at := uint32(0), 32; i < le.Uint32(b[16:]); i++ {
		switch le.Uint32(b[at:]) {
		case 0x19: // LC_SEGMENT_64
			switch strings.TrimRight(string(b[at+8:at+24]), "\x00") {
			case "__TEXT":
				text = at
			case "__LINKEDIT":
				link = at
			}
		case 0x1d: // LC_CODE_SIGNATURE
			sig = at
		}
		at += int(le.Uint32(b[at+4:]))
	}
	if text == 0 || link == 0 || sig == 0 {
		fail("%s: no __TEXT, no __LINKEDIT or no signature's place", in)
	}
	end := uint64(le.Uint32(b[sig+8:]))
	linkAt := le.Uint64(b[link+40:])
	if end+uint64(le.Uint32(b[sig+12:])) != uint64(len(b)) || linkAt+le.Uint64(b[link+48:]) != uint64(len(b)) || end%16 != 0 {
		fail("%s: the signature isn't the file's end", in)
	}
	b = b[:end]

	need := blob(0xfade0c01, make([]byte, 4)) // no requirement
	xml := blob(0xfade7171, property(names))
	asn := blob(0xfade7172, der(names))
	cms := blob(0xfade0b01, nil)
	const slots, head = 7, 88
	pages := (len(b) + page - 1) / page
	hashes := head + len(id) + 1 + slots*32
	dir := make([]byte, 0, hashes+pages*32)
	size := hashes + pages*32
	total := 12 + 5*8 + size + len(need) + len(xml) + len(asn) + len(cms)

	// The load commands are hashed too, so they are written first.
	le.PutUint32(b[sig+12:], uint32(total))
	le.PutUint64(b[link+48:], end+uint64(total)-linkAt)
	le.PutUint64(b[link+32:], (end+uint64(total)-linkAt+16383)&^16383)

	for _, v := range []uint32{0xfade0c02, uint32(size), 0x20400, 2 /* ad hoc */, uint32(hashes), head, slots, uint32(pages), uint32(end),
		32<<24 | 2<<16 | 12 /* SHA-256, pages of 2^12 */, 0, 0, 0, 0} {
		dir = be.AppendUint32(dir, v)
	}
	for _, v := range []uint64{0, le.Uint64(b[text+40:]), le.Uint64(b[text+48:]), 1 /* the main program */} {
		dir = be.AppendUint64(dir, v)
	}
	dir = append(append(dir, id...), 0)
	for k := slots; k > 0; k-- { // slot 7 stands first, 1 last
		var h [32]byte
		switch k {
		case 2:
			h = sha256.Sum256(need)
		case 5:
			h = sha256.Sum256(xml)
		case 7:
			h = sha256.Sum256(asn)
		}
		dir = append(dir, h[:]...)
	}
	for at := 0; at < len(b); at += page {
		h := sha256.Sum256(b[at:min(at+page, len(b))])
		dir = append(dir, h[:]...)
	}
	if len(dir) != size {
		fail("the code directory has %d bytes, not %d", len(dir), size)
	}

	b = be.AppendUint32(be.AppendUint32(be.AppendUint32(b, 0xfade0cc0), uint32(total)), 5)
	parts := []struct {
		slot uint32
		b    []byte
	}{{0, dir}, {2, need}, {5, xml}, {7, asn}, {0x10000, cms}}
	at := 12 + 8*len(parts)
	for _, s := range parts {
		b = be.AppendUint32(be.AppendUint32(b, s.slot), uint32(at))
		at += len(s.b)
	}
	for _, s := range parts {
		b = append(b, s.b...)
	}
	if err := os.WriteFile(out, b, 0o755); err != nil {
		fail("%v", err)
	}
}
