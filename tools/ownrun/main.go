// Command ownrun runs a person's own files as one program (bin/arbace, doc/core/OWN-FILES-SURVEY.md §7): each language on its own
// machine, the calls between them read from a table arbace.kernel.own derived from the files, so no program needs a Go build.
//
//	ownrun run TABLE [ARG...]   the program of the table run with the arguments; its output and its status are the program's
//	ownrun build TABLE OUT      the program of the table as one executable, OUT: this one and what the table names (bundle.go), which run
//	                            anywhere with its arguments is the program
//	ownrun py LIB PATH NAME [ARG...]   the one Python file PATH, NAME as the person wrote it (python.go)
//	ownrun scheme-face FILE     what the Scheme file defines and imports, as data on stdout (names, arities, lines), read by si's
//	                            reader; a text it cannot read: (error LINE MESSAGE), status 2
//
// The files start in the table's order, the program last. C's start and end bracket the rest (its runtime calls main, where the
// others run, and its exit flushes what is left), OCaml's are inside C's, so every language ends as it does alone.
package main

import (
	"fmt"
	"os"
	"runtime/debug"
)

func main() {
	// the calls between languages nest on Go's stack (tools/boundrun/main.go says why this much)
	debug.SetMaxStack(2000000000)
	if err := openCarried(); err != nil {
		fmt.Fprintf(os.Stderr, "arbace: %v; build it again\n", err)
		os.Exit(70)
	}
	if carried != nil {
		os.Exit(run("table.ae", os.Args[1:]))
	}
	if len(os.Args) >= 3 {
		switch os.Args[1] {
		case "run":
			os.Exit(run(os.Args[2], os.Args[3:]))
		case "build":
			if len(os.Args) == 4 {
				if err := build(os.Args[2], os.Args[3]); err != nil {
					fmt.Fprintf(os.Stderr, "arbace: %v\n", err)
					os.Exit(1)
				}
				return
			}
		case "py":
			if len(os.Args) >= 5 {
				os.Exit(pythonAlone(os.Args[2], os.Args[3], os.Args[4], os.Args[5:]))
			}
		case "scheme-face":
			os.Exit(schemeFace(os.Args[2]))
		}
	}
	fmt.Fprintln(os.Stderr, "usage: ownrun run TABLE [ARG...] | ownrun build TABLE OUT | ownrun py LIB PATH NAME [ARG...] | ownrun scheme-face FILE")
	os.Exit(2)
}

// broken ends the run for a fault of the runner's own, never the program's: status 70.
func broken(format string, a ...any) {
	fmt.Fprintf(os.Stderr, "arbace: internal: "+format+"\n", a...)
	os.Exit(70)
}
