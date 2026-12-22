// The fixture of fmascan's self-test (bin/fmascan selftest): built fused (the default) and unfused (-tags unfused), for
// arm64 and for amd64 at GOAMD64=v1 and v3, its package arbace/fx standing for a crop's own package.
package main

import (
	"fmt"
	"os"
	"strconv"

	"arbace/fx"
)

func main() {
	a, _ := strconv.ParseFloat(os.Args[1], 64)
	b, _ := strconv.ParseFloat(os.Args[2], 64)
	c, _ := strconv.ParseFloat(os.Args[3], 64)
	fmt.Println(fx.Madd(a, b, c), fx.Exact(a, b, c))
}
