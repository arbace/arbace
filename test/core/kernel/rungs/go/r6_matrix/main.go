// rungs-by-hand, shape 6: a matrix by rows (../../c/r6_matrix.c, the fixture's own code in the shapes of gcc's torture
// pr38048-2.c:3 inv_J and of the Benchmarks Game's mandelbrot-3.c:42 row pointer).
// int a[][2] only indexed: a slice of rows, [][2]int32 (m[:], big[1:]); a row pointer bitmap + bytesPerRow*y written and
// never kept: the row's subslice.
// Expected output: ../../expected/r6_matrix.out.
package main

import (
	"fmt"
	"os"
)

func twoRows(a [][2]int32) int32 {
	s := int32(0)
	for _, row := range a[:2] {
		s += row[0]*10 + row[1]
	}
	return s
}

func local() int32 {
	m := [2][2]int32{{1, 2}, {4, 8}}
	return twoRows(m[:])
}

func rows(bitmap []byte, bytesPerRow, n int) {
	for y := range n {
		row := bitmap[bytesPerRow*y : bytesPerRow*(y+1)]
		for x := 0; x < bytesPerRow*8; x += 2 {
			v := 1
			if (x+y)%3 == 0 {
				v = 3
			}
			row[x>>3] |= byte(v << 6 >> (x & 7))
		}
	}
}

func main() {
	if local() != 60 {
		os.Exit(134) // C: abort()
	}
	big := [3][2]int32{{10, 20}, {30, 40}, {50, 60}}
	fmt.Printf("local %d big %d tail %d\n", local(), twoRows(big[:]), twoRows(big[1:]))
	var bm [4 * 3]byte
	rows(bm[:], 3, 4)
	for i, b := range bm {
		sep := " "
		if i%3 == 2 {
			sep = "\n"
		}
		fmt.Printf("%02x%s", b, sep)
	}
}
