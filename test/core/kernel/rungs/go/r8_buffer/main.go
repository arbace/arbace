// rungs-by-hand, shape 8: a buffer that is written and returned (../../c/r8_buffer.c, the fixture's own code in the shapes
// of gcc's torture pr44852.c:2 sf and of musl's strcpy).
// carry's (end, start): the slice buf[start:end], read and written backwards, its returned pointer an index. stamp returns
// its parameter on every path: no result, the caller uses its own array (stamp(b+4, ...) - 4 is b).
// Expected output: ../../expected/r8_buffer.out.
package main

import (
	"bytes"
	"fmt"
)

// carry increments a decimal string by one and returns the index of the last digit changed.
func carry(s []byte) int {
	p := len(s)
	for p > 0 {
		p--
		if s[p] != '9' {
			s[p]++
			return p
		}
		s[p] = '0'
	}
	return 0
}

func stamp(dest []byte, tag string, n int32) {
	k := copy(dest, tag)
	dest[k] = '-'
	dest[k+1] = byte('0' + n%10)
	dest[k+2] = 0
}

// cstr is a C string's bytes up to its 0.
func cstr(b []byte) string {
	if i := bytes.IndexByte(b, 0); i >= 0 {
		return string(b[:i])
	}
	return string(b)
}

func main() {
	s := []byte("1299\x00")
	for e := 4; e >= 1; e-- {
		r := carry(s[:e])
		fmt.Printf("end %d -> %d %s\n", e, r, cstr(s))
	}
	t := []byte("999\x00")
	r := carry(t[:3])
	same := 0
	if r == 0 {
		same = 1
	}
	fmt.Printf("all nines -> %d %s %d\n", r, cstr(t), same)

	var b [16]byte
	stamp(b[:], "run", 47)
	fmt.Printf("%s %d\n", cstr(b[:]), 1) // C: p == b, stamp returns its parameter
	stamp(b[4:], "x", 3)
	fmt.Println(cstr(b[:]))
}
