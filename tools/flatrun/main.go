// Command flatrun runs a unit of the core's flat dialect (doc/core/SPEC.md §10, §12) on the core's evaluator, go/arbace/coreflat
// over ci's program and crt's memory, as tools/cirun runs a node program; with --nodes it runs a node program on ci itself (the
// oracle, cirun's run in the same executable, so that both share one build). Usage: flatrun [--nodes] [--env] [--mutate M]
// FILE [ARG...]; the program's status is flatrun's, a fault reported on the standard error as "flatrun: fault: ...", flatrun's
// own failures (no file, a refused unit, no entry, a panic of the evaluator's) as "flatrun: internal: ..." with status 70.
// --mutate names one of coreflat's negative controls (coreflat.Mutate): the evaluator's definitions changed one way.
package main

import (
	"bufio"
	"fmt"
	"os"
	"path/filepath"
	"runtime/debug"

	"arbace/ci"
	_ "arbace/cix86" // functions of machine code run on x86i (queue 522c), as tools/cirun
	"arbace/coreflat"
	"arbace/crt"
)

func internal(out *bufio.Writer, format string, a ...any) {
	if out != nil {
		out.Flush()
	}
	fmt.Fprintf(os.Stderr, "flatrun: internal: "+format+"\n", a...)
	os.Exit(70)
}

func main() {
	args := os.Args[1:]
	nodes, env := false, false
	for len(args) > 0 && (args[0] == "--nodes" || args[0] == "--env" || args[0] == "--mutate") {
		switch args[0] {
		case "--nodes":
			nodes = true
		case "--env":
			env = true
		default:
			if len(args) < 2 {
				internal(nil, "--mutate: no mutation")
			}
			coreflat.Mutate = args[1]
			args = args[1:]
		}
		args = args[1:]
	}
	if len(args) < 1 {
		internal(nil, "usage: flatrun [--nodes] [--env] [--mutate M] FILE [ARG...]")
	}
	text, err := os.ReadFile(args[0])
	if err != nil {
		internal(nil, "%v", err)
	}
	out := bufio.NewWriterSize(os.Stdout, 1<<16)
	defer func() {
		if r := recover(); r != nil {
			internal(out, "%v\n%s", r, debug.Stack())
		}
	}()
	m := crt.NewMem()
	sys := crt.NewSys(m, os.Stdin, out, os.Stderr)
	p := ci.NewProg(sys)
	if env {
		p.Env = os.Environ()
	}
	// the program run again as a child process (crt's spawn.go): this flatrun, its flags, the file's absolute path
	if exe, err := os.Executable(); err == nil {
		if r, err := filepath.EvalSymlinks(exe); err == nil {
			exe = r
		}
		file, _ := filepath.Abs(args[0])
		sys.SelfExe, sys.Argv0 = exe, "a.out"
		sys.Self = []string{exe}
		if nodes {
			sys.Self = append(sys.Self, "--nodes")
		}
		if env {
			sys.Self = append(sys.Self, "--env")
		}
		if coreflat.Mutate != "" {
			sys.Self = append(sys.Self, "--mutate", coreflat.Mutate)
		}
		sys.Self = append(sys.Self, file)
	}
	sys.StdFiles = [3]*os.File{os.Stdin, os.Stdout, os.Stderr}
	var start, entry *ci.Func
	if nodes {
		tops, err := ci.Parse(string(text))
		if err != nil {
			internal(out, "%v", err)
		}
		l := ci.NewLoader(p)
		for _, t := range tops {
			l.Top(t)
		}
		start, entry = l.Start, l.Entry
	} else {
		fl, err := coreflat.LoadText(p, string(text))
		if err != nil {
			internal(out, "%v", err)
		}
		start, entry = fl.L.Start, fl.L.Entry
	}
	if entry == nil {
		internal(out, "no entry")
	}
	argv := append([]string{"a.out"}, args[1:]...)
	status, fault := p.RunMain(start, entry, argv)
	out.Flush()
	if fault != nil {
		fmt.Fprintln(os.Stderr, "flatrun: fault:", fault)
	}
	os.Exit(status)
}
