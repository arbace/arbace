// rungs-by-hand, shape 7: a string to its 0 (../../c/r7_string.c, the fixture's own code in the shape of musl's
// src/stdlib/atoi.c:4, called on argv[1] as fannkuchredux.c:82 and fft.c:154 call atoi). Run with the argument "  -12".
// const char *s read forward to its 0, never written, kept or compared: a Go string; past its end it reads C's 0, so a
// caller passes a literal, an argument, or a char array's bytes (string(buf[:]), its 0 inside).
// Expected output: ../../expected/r7_string.out.
package main

import (
	"fmt"
	"os"
)

func blank(c byte) bool { return c == ' ' || (c >= '\t' && c <= '\r') }

func parseInt(s string) int32 {
	at := func(i int) byte {
		if i < len(s) {
			return s[i]
		}
		return 0
	}
	i := 0
	v, neg := uint32(0), false
	for blank(at(i)) {
		i++
	}
	if at(i) == '-' || at(i) == '+' {
		neg = at(i) == '-'
		i++
	}
	for at(i) >= '0' && at(i) <= '9' {
		v = v*10 + uint32(at(i)-'0')
		i++
	}
	if neg {
		v = -v
	}
	return int32(v)
}

func main() {
	n := int32(7)
	if len(os.Args) > 1 {
		n = parseInt(os.Args[1])
	}
	in := []string{"42", "  -17x", "\v\t+8", "+-3", "", "2147483647", "-2147483648", "2147483648", "99999999999", "0012", " 1 2"}
	fmt.Printf("argv %d\n", n)
	for i, s := range in {
		fmt.Printf("[%d] %d\n", i, parseInt(s))
	}
	buf := [8]byte{'1', '2', '3'}
	buf[3] = '4'
	fmt.Printf("buf %d\n", parseInt(string(buf[:])))
}
