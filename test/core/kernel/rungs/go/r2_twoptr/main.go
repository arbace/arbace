// rungs-by-hand, shape 2: a two-pointer loop to an end pointer (../../c/r2_twoptr.c, the fixture's own code in the shape
// of gcc's torture 961125-1.c:2 begfield). The pair (p, end) is one string, never written: a Go string; the moving
// pointers are indices into it, the pointer returned that index.
// Expected output: ../../expected/r2_twoptr.out.
package main

import (
	"fmt"
	"os"
)

// fieldStart returns the offset in s of the field after fields separators, then skip bytes more when they fit.
func fieldStart(s string, sep byte, fields, skip int) int {
	end := len(s)
	p := 0
	for fields > 0 && p < end {
		q := p
		for q < end && s[q] != sep {
			q++
		}
		if q < end {
			p = q + 1
		} else {
			p = q
		}
		fields--
	}
	if end-p >= skip {
		p += skip
	}
	return p
}

func main() {
	s := ":ab"
	if fieldStart(s[:3], ':', 1, 1) != 2 {
		os.Exit(134) // C: abort()
	}
	fmt.Printf("first: %d\n", fieldStart(s[:3], ':', 1, 1))

	line := "alpha:beta:gamma:delta"
	for f := 0; f <= 5; f++ {
		for k := 0; k <= 3; k += 3 {
			fmt.Printf("fields %d skip %d -> %d\n", f, k, fieldStart(line, ':', f, k))
		}
	}
	// a window that ends before the line does: end inside the array
	fmt.Printf("window -> %d\n", 6+fieldStart(line[6:12], ':', 2, 9))
}
