// rungs-by-hand, shape 2: a two-pointer loop to an end pointer (../../c/r2_twoptr.c, the fixture's own code and task). The
// bytes are never written: the pair (p, end) is a Go string, the moving pointer an index into it and the result that index.
// Expected output: ../../expected/r2_twoptr.out.
package main

import (
	"fmt"
	"os"
)

func worth(s string, zero byte, least int) int {
	keep := min(least, len(s))
	p := 0
	for p < len(s) && s[p] >= zero && s[p] <= zero+9 {
		p++
	}
	for p > keep && s[p-1] == zero {
		p--
	}
	return p
}

func main() {
	const sum = "7300"
	if worth(sum, '0', 1) != 2 {
		os.Exit(134)
	}
	if worth(sum, '0', 3) != 3 || worth(sum[:1], '0', 6) != 1 {
		os.Exit(134)
	}
	const line = "3.1400 m, 20.0000 kg, .5"
	for least := 0; least < 6; least += 2 {
		a, b := 2+worth(line[2:8], '0', least), 13+worth(line[13:24], '0', least)
		fmt.Printf("%d: %s and %s\n", least, line[:a], line[10:b])
	}
	fmt.Printf("%d %d\n", 5+worth(line[5:5], '0', 0), 13+worth(line[13:16], '0', 1))
}
