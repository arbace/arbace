package main

import (
	"fmt"
	"sort"

	"arbace/oi"
)

// printExternals prints the externals oi implements, one a line, sorted: what test/core/bound/ocaml-externals.txt holds, by
// which the boundary's check refuses an OCaml side's external (arbace/kernel/bound.ae); bin/core-kernel bound-build fails when
// the file and this differ.
func printExternals() {
	names := make([]string, 0, len(oi.Externals))
	for n := range oi.Externals {
		names = append(names, n)
	}
	sort.Strings(names)
	for _, n := range names {
		fmt.Println(n)
	}
}
