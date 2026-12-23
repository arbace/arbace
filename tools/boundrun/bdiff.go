package main

import (
	"fmt"
	"os"
	"strings"

	"arbace/corebound"
	"arbace/coreunits"
	"arbace/scm"
)

// The generated programs of bin/core-kernel bound-diff (doc/core/SPEC.md §53): random programs over CR8's boundary, quartet's worlds
// (Scheme, OCaml, JavaScript, Python and C), each a boundary unit whose Go type the bound-diff build adds to a copy of coreunits and
// registers here by a generated file (bdiff_units.go); the core build registers none. A program runs as quartet does (runQuartet),
// its unit in quartet's place.

// joiner is a boundary unit's Go type as runQuartet uses it: its Join of the managed worlds.
type joiner interface {
	Join(ws ...corebound.Managed) *corebound.Join
}

// bdiffUnits is filled by bdiff_units.go, in the executables bin/core-kernel bound-diff builds only: a program's name, its unit's
// constructor over its flat world.
var bdiffUnits = map[string]func(*corebound.World) joiner{}

// quartetUnit is the unit openQuartet joins the worlds at: quartet's, or a generated program's (runBdiff).
var quartetUnit = func(w *corebound.World) joiner { return coreunits.NewQuartet(w) }

// runBdiff runs the generated program name at path as quartet runs (MODE core, composed or compiled), its unit bdiffUnits'; a
// program with a Haskell world (bound-diff --hs, doc/core/SPEC.md §53.7) as quintet runs, over the library's STG libs (the road
// compiled not for it: its Haskell side has no packages here).
func runBdiff(name, path, mode, facts, libs string) int {
	mk := bdiffUnits[name]
	if mk == nil {
		fmt.Fprintf(os.Stderr, "boundrun bdiff: no program %s in this executable (bin/core-kernel bound-diff builds it)\n", name)
		return 2
	}
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	if mod := hsModule(string(raw)); mod != "" {
		if libs == "" || mode == "compiled" {
			fmt.Fprintf(os.Stderr, "boundrun bdiff: %s has a Haskell world: the modes core and composed, with --libs DIR\n", name)
			return 2
		}
		quintetSide.name, quintetSide.module, quintetSide.unit = name, mod, mk
		return runProgram(name, path, mode, facts, false, func(path, mode, facts string, controls bool) int {
			return runQuintet(path, mode, quintetRun{libs: libs, facts: facts})
		})
	}
	quartetUnit = mk
	return runProgram(name, path, mode, facts, false, runQuartet)
}

// hsModule is the program's Haskell module beside Bound, the last of its Haskell world's :modules ["Bound" "MODULE"]; "" without
// a Haskell world.
func hsModule(text string) string {
	for _, line := range strings.Split(text, "\n") {
		if strings.HasPrefix(line, "(op [] bound.world ") && strings.Contains(line, ":crop :haskell ") {
			if _, s, ok := strings.Cut(line, ":modules ["); ok {
				if s, _, ok = strings.Cut(s, "]"); ok {
					if f := strings.Fields(s); len(f) > 0 {
						return strings.Trim(f[len(f)-1], `"`)
					}
				}
			}
		}
	}
	return ""
}

// dumpBdiff writes the Scheme side's dump and the JavaScript side's IR of the generated program at path, before its unit exists:
// each of the boundary unit's imports into Scheme (its :from "scheme") and each resource's drop_R defined as a control primitive of
// its arity, as the Scheme world's Install defines it, so that si's dumper resolves it as the run will.
func dumpBdiff(path, scmOut, jsOut string) bool {
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	for _, line := range strings.Split(string(raw), "\n") {
		// a resource's drop, an import of every world its own handles reach (drop_R, one parameter)
		if strings.HasPrefix(line, "(op [] bound.resource [] ") {
			if i := strings.Index(line, ":sym_name \""); i >= 0 {
				r := line[i+len(":sym_name \""):]
				p := scm.Def("drop_"+r[:strings.Index(r, "\"")], 1, 1, nil)
				p.Ctl = func(*scm.M, []any) (any, bool) { panic("boundrun bdiff-dump: a drop called while dumping") }
			}
			continue
		}
		if !strings.HasPrefix(line, "(op [] bound.import [] ") || !strings.Contains(line, ":from \"scheme\"") {
			continue
		}
		name, n, ok := importArity(line)
		if !ok {
			fmt.Fprintln(os.Stderr, "boundrun bdiff-dump: an import unread:", line)
			return false
		}
		p := scm.Def(name, n, n, nil)
		p.Ctl = func(*scm.M, []any) (any, bool) { panic("boundrun bdiff-dump: an import called while dumping") }
	}
	t := &trio{duo: &duo{text: string(raw), root: rootOf(path)}}
	return t.dump(scmOut, jsOut)
}

// importArity is a bound.import line's :sym_name and the count of its :sig's parameters (the items of its first vector, at the
// top level of the vector).
func importArity(line string) (string, int, bool) {
	i := strings.Index(line, ":sym_name \"")
	if i < 0 {
		return "", 0, false
	}
	name := line[i+len(":sym_name \""):]
	name = name[:strings.Index(name, "\"")]
	j := strings.Index(line, ":sig (fn [")
	if j < 0 {
		return "", 0, false
	}
	s := line[j+len(":sig (fn ["):]
	n, depth, in, str := 0, 0, false, false
	for k := 0; k < len(s); k++ {
		c := s[k]
		switch {
		case str:
			if c == '\\' {
				k++
			} else if c == '"' {
				str = false
			}
			continue
		case c == '"':
			str = true
			if depth == 0 && !in {
				n, in = n+1, true
			}
			continue
		case depth == 0 && c == ']':
			return name, n, true
		case c == '(' || c == '[' || c == '{':
			if depth == 0 && !in {
				n, in = n+1, true
			}
			depth++
		case c == ')' || c == ']' || c == '}':
			depth--
		case c == ' ':
			if depth == 0 {
				in = false
			}
		default:
			if depth == 0 && !in {
				n, in = n+1, true
			}
		}
	}
	return "", 0, false
}
