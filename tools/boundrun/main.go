// Command boundrun is CR8's proof driver (doc/core/SPEC.md §20.8, bin/core-kernel bound-sample): the boundary programs of
// test/core/bound run through go/arbace/corebound's runtime and its generated adapters.
//
//	boundrun bzip2 CORE SAMPLES [VIA]   bzip2 1.0.8's make-test cases (SAMPLES holds sample{1,2,3}.{ref,bz2}) and clib's
//	                                    test case, through today's bridge (clib, the node program on ci) and through the
//	                                    boundary unit bzip2 over the flat world CORE (bzip2's node program raised, on CR3's
//	                                    evaluator), each output byte for byte against the other bridge's and the files';
//	                                    VIA: clib,unit (default), or nodes (the boundary over the node program on ci) added;
//	                                    then the controls of the table of handles
//	boundrun mixed CORE VIA [--controls]
//	                                    the mixed program test/core/bound/mixed.core: its C side (the file's flat unit on
//	                                    CR3's evaluator, VIA unit; or test/core/bound/mixed.nodes on ci, VIA nodes) and its
//	                                    Scheme side (its bound.side unit, on si's runtime) through the boundary unit mixed;
//	                                    the program's output on stdout; --controls: then the runtime's controls, a line each
//
// The exit status is 0 when every case holds and every control is refused with its message.
package main

import (
	"bytes"
	"crypto/sha256"
	"fmt"
	"os"
	"strconv"
	"strings"
	"time"

	"arbace/clib"
	"arbace/clib/bzip2"
	"arbace/corebound"
	"arbace/scm"
)

func main() {
	if len(os.Args) < 3 {
		fmt.Fprintln(os.Stderr, "boundrun bzip2 CORE SAMPLES [VIA] | mixed CORE VIA [--controls]")
		os.Exit(2)
	}
	ok := false
	switch os.Args[1] {
	case "bzip2":
		via := "clib,unit"
		if len(os.Args) > 4 {
			via = os.Args[4]
		}
		ok = runBzip2(os.Args[2], os.Args[3], strings.Split(via, ","))
	case "mixed":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun mixed CORE VIA [--controls]")
			os.Exit(2)
		}
		ok = runMixed(os.Args[2], os.Args[3], len(os.Args) > 4 && os.Args[4] == "--controls")
	default:
		fmt.Fprintln(os.Stderr, "boundrun: no mode", os.Args[1])
		os.Exit(2)
	}
	if !ok {
		os.Exit(1)
	}
}

// trapOf runs f and gives the boundary's trap it raised, or nil.
func trapOf(f func()) (t *corebound.Trap) {
	defer func() {
		if r := recover(); r != nil {
			if x, isTrap := r.(*corebound.Trap); isTrap {
				t = x
				return
			}
			panic(r)
		}
	}()
	f()
	return nil
}

// control runs f, which must raise the trap whose message contains want.
func control(name, want string, f func()) bool {
	t := trapOf(f)
	switch {
	case t == nil:
		fmt.Printf("   FAIL control %s: no trap (want %q)\n", name, want)
		return false
	case !strings.Contains(t.Error(), want):
		fmt.Printf("   FAIL control %s: trapped %q, want %q\n", name, t.Error(), want)
		return false
	}
	fmt.Printf("   ok   control %s: refused: %s\n", name, t.Error())
	return true
}

// ---------------------------------------------------------------------------------------------------------------
// bzip2

const (
	bzRun       = 0
	bzFinish    = 2
	bzOK        = 0
	bzRunOK     = 1
	bzFinishOK  = 3
	bzStreamEnd = 4
	chunk       = 1 << 16
)

// bridge is bzip2's stream API through one bridge.
type bridge interface {
	compress(in []byte, level, work int) ([]byte, error)
	decompress(in []byte, small int) ([]byte, error)
}

// clibBridge is today's bridge, pybz2's: the library's node program on ci through clib, its stream a malloc'd block whose
// fields the glue writes by their offsets.
type clibBridge struct{ l *clib.Lib }

func (c clibBridge) compress(in []byte, level, work int) ([]byte, error) {
	l := c.l
	s := l.Malloc(80)
	l.M.Fill(s, 0, 80)
	defer l.Free(s)
	if r := int32(l.Call("BZ2_bzCompressInit", int64(s), int64(level), 0, int64(work))); r != bzOK {
		return nil, fmt.Errorf("BZ2_bzCompressInit %d", r)
	}
	defer l.Call("BZ2_bzCompressEnd", int64(s))
	ip := l.Malloc(uint64(len(in)) + 1)
	defer l.Free(ip)
	l.Write(ip, in)
	op := l.Malloc(chunk)
	defer l.Free(op)
	l.Store64(s, ip)
	l.Store32(s+8, uint32(len(in)))
	var out []byte
	for {
		l.Store64(s+24, op)
		l.Store32(s+32, chunk)
		r := int32(l.Call("BZ2_bzCompress", int64(s), bzFinish))
		out = append(out, l.Read(op, uint64(chunk-l.Load32(s+32)))...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != bzFinishOK {
			return nil, fmt.Errorf("BZ2_bzCompress %d", r)
		}
	}
}

func (c clibBridge) decompress(in []byte, small int) ([]byte, error) {
	l := c.l
	s := l.Malloc(80)
	l.M.Fill(s, 0, 80)
	defer l.Free(s)
	if r := int32(l.Call("BZ2_bzDecompressInit", int64(s), 0, int64(small))); r != bzOK {
		return nil, fmt.Errorf("BZ2_bzDecompressInit %d", r)
	}
	defer l.Call("BZ2_bzDecompressEnd", int64(s))
	ip := l.Malloc(uint64(len(in)) + 1)
	defer l.Free(ip)
	l.Write(ip, in)
	op := l.Malloc(chunk)
	defer l.Free(op)
	l.Store64(s, ip)
	l.Store32(s+8, uint32(len(in)))
	var out []byte
	for {
		l.Store64(s+24, op)
		l.Store32(s+32, chunk)
		r := int32(l.Call("BZ2_bzDecompress", int64(s)))
		got := chunk - l.Load32(s+32)
		out = append(out, l.Read(op, uint64(got))...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != bzOK {
			return nil, fmt.Errorf("BZ2_bzDecompress %d", r)
		}
		if got == 0 && l.Load32(s+8) == 0 {
			return nil, fmt.Errorf("BZ2_bzDecompress: truncated")
		}
	}
}

// coreBridge is the boundary unit bzip2 (test/core/bound/bzip2.core) over a flat world: the stream an own handle of
// the flat resource bz_stream, the input and each output chunk Go arrays pinned into the world (no copy), the stream's
// fields written through a view at the offsets the library reports (pybz2_layout), every call through the generated
// adapters with the locks its import declares.
type coreBridge struct {
	bz              *corebound.Bzip2
	nextIn, availIn uint64
	nextOut, avOut  uint64
}

const op = "boundrun"

func newCoreBridge(w *corebound.World) *coreBridge {
	bz := corebound.NewBzip2(w)
	w.B.Acquire(op, "py/gil")
	c := &coreBridge{bz: bz}
	if n := bz.I_pybz2_layout(0); n != 80 {
		panic(fmt.Sprintf("sizeof(bz_stream) %d", n))
	}
	c.nextIn, c.availIn = uint64(bz.I_pybz2_layout(1)), uint64(bz.I_pybz2_layout(2))
	c.nextOut, c.avOut = uint64(bz.I_pybz2_layout(5)), uint64(bz.I_pybz2_layout(6))
	return c
}

func (c *coreBridge) run(in []byte, init func(s corebound.Handle) int64, step func(s corebound.Handle) int64, end func(s corebound.Handle) int64, ok int64) (out []byte, err error) {
	w := c.bz.W
	s := c.bz.New_bz_stream()
	defer w.B.Drop(op, s, "bz_stream")
	if r := init(s); r != bzOK {
		return nil, fmt.Errorf("init %d", r)
	}
	defer end(s)
	v := w.View(op, s, "bz_stream")
	pin := w.NewPin(in)
	defer w.B.Drop(op, pin, "pin")
	v.StoreAddr(c.nextIn, pin, "pin", 0)
	v.Store32(c.availIn, uint32(len(in)))
	for {
		buf := make([]byte, chunk)
		h := w.NewPin(buf)
		v.StoreAddr(c.nextOut, h, "pin", 0)
		v.Store32(c.avOut, chunk)
		r := step(s)
		got := chunk - v.Load32(c.avOut)
		w.B.Drop(op, h, "pin")
		out = append(out, buf[:got]...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != ok {
			return nil, fmt.Errorf("step %d", r)
		}
		if got == 0 && v.Load32(c.availIn) == 0 && ok == bzOK {
			return nil, fmt.Errorf("truncated")
		}
	}
}

func (c *coreBridge) compress(in []byte, level, work int) ([]byte, error) {
	bz := c.bz
	return c.run(in,
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzCompressInit(s, int64(level), 0, int64(work)) },
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzCompress(s, bzFinish) },
		bz.I_BZ2_bzCompressEnd, bzFinishOK)
}

func (c *coreBridge) decompress(in []byte, small int) ([]byte, error) {
	bz := c.bz
	return c.run(in,
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzDecompressInit(s, 0, int64(small)) },
		bz.I_BZ2_bzDecompress, bz.I_BZ2_bzDecompressEnd, bzOK)
}

func sum(b []byte) string { return fmt.Sprintf("%x", sha256.Sum256(b))[:16] }

func runBzip2(core, samples string, via []string) bool {
	ok := true
	type named struct {
		name string
		b    bridge
		w    *corebound.World
	}
	var bs []named
	for _, v := range via {
		t0 := time.Now()
		switch v {
		case "clib":
			bs = append(bs, named{"clib", clibBridge{clib.Open("bzip2", bzip2.Nodes)}, nil})
		case "unit":
			text, err := os.ReadFile(core)
			if err != nil {
				fmt.Println("boundrun:", err)
				return false
			}
			w, err := corebound.OpenUnit("bzip2", string(text), corebound.NewBoundary())
			if err != nil {
				fmt.Println("boundrun: loading the flat unit:", err)
				return false
			}
			bs = append(bs, named{"unit", newCoreBridge(w), w})
		case "nodes":
			w, err := corebound.OpenNodes("bzip2", bzip2.Nodes, corebound.NewBoundary())
			if err != nil {
				fmt.Println("boundrun:", err)
				return false
			}
			bs = append(bs, named{"nodes", newCoreBridge(w), w})
		default:
			fmt.Println("boundrun: no bridge", v)
			return false
		}
		fmt.Printf("   --   %s opened in %d ms\n", v, time.Since(t0).Milliseconds())
	}
	read := func(f string) []byte {
		b, err := os.ReadFile(samples + "/" + f)
		if err != nil {
			fmt.Println("boundrun:", err)
			os.Exit(1)
		}
		return b
	}
	type kase struct {
		name  string
		want  []byte // nil: the bridges agree with one another only
		check func(out []byte) bool
		run   func(b bridge) ([]byte, error)
	}
	var cases []kase
	for i, n := range []string{"1", "2", "3"} {
		level := i + 1
		ref, bz := read("sample"+n+".ref"), read("sample"+n+".bz2")
		cases = append(cases, kase{name: fmt.Sprintf("compress sample%s.ref -%d", n, level), want: bz,
			run: func(b bridge) ([]byte, error) { return b.compress(ref, level, 30) }})
	}
	for _, n := range []string{"1", "2", "3"} {
		ref, bz := read("sample"+n+".ref"), read("sample"+n+".bz2")
		small := 0
		if n == "3" {
			small = 1
		}
		nm := "decompress sample" + n + ".bz2"
		if small == 1 {
			nm += " -s"
		}
		cases = append(cases, kase{name: nm, want: ref, run: func(b bridge) ([]byte, error) { return b.decompress(bz, small) }})
	}
	hello := []byte("hello hello hello hello, bzip2\n")
	cases = append(cases, kase{name: "clib_test's TestBzip2 (compress -9, then back)", run: func(b bridge) ([]byte, error) {
		z, err := b.compress(hello, 9, 0)
		if err != nil {
			return nil, err
		}
		back, err := b.decompress(z, 0)
		if err != nil {
			return nil, err
		}
		if !bytes.Equal(back, hello) {
			return nil, fmt.Errorf("decompressed %q", back)
		}
		return z, nil
	}})
	for _, k := range cases {
		var first []byte
		var line []string
		good := true
		for i, b := range bs {
			t0 := time.Now()
			var out []byte
			var err error
			if t := trapOf(func() { out, err = k.run(b.b) }); t != nil {
				err = t
			}
			ms := time.Since(t0).Milliseconds()
			switch {
			case err != nil:
				good = false
				line = append(line, fmt.Sprintf("%s: %v", b.name, err))
				continue
			case k.want != nil && !bytes.Equal(out, k.want):
				good = false
				line = append(line, fmt.Sprintf("%s: %d bytes %s, not the file's", b.name, len(out), sum(out)))
			case i > 0 && !bytes.Equal(out, first):
				good = false
				line = append(line, fmt.Sprintf("%s: %d bytes %s, not %s's", b.name, len(out), sum(out), bs[0].name))
			default:
				line = append(line, fmt.Sprintf("%s %d bytes %s in %d ms", b.name, len(out), sum(out), ms))
			}
			if i == 0 {
				first = out
			}
		}
		mark := "   ok   "
		if !good {
			mark, ok = "   FAIL ", false
		}
		same := "the same bytes"
		if k.want != nil {
			same = "the file's bytes"
		}
		fmt.Printf("%s%s: %s (%s)\n", mark, k.name, strings.Join(line, "; "), same)
	}
	for _, b := range bs {
		if b.w == nil {
			continue
		}
		cb := b.b.(*coreBridge)
		w := b.w
		ok = control(b.name+" own-freed-twice", "freed twice", func() {
			s := cb.bz.New_bz_stream()
			w.B.Drop(op, s, "bz_stream")
			w.B.Drop(op, s, "bz_stream")
		}) && ok
		ok = control(b.name+" freed-then-used", "used after it was freed", func() {
			s := cb.bz.New_bz_stream()
			w.B.Drop(op, s, "bz_stream")
			cb.bz.I_BZ2_bzCompressEnd(s)
		}) && ok
		ok = control(b.name+" s32-range", "1099511627776 is not a s32", func() {
			s := cb.bz.New_bz_stream()
			defer w.B.Drop(op, s, "bz_stream")
			cb.bz.I_BZ2_bzCompressInit(s, 1<<40, 0, 0)
		}) && ok
		ok = control(b.name+" view-bounds", "past its 80 bytes", func() {
			s := cb.bz.New_bz_stream()
			defer w.B.Drop(op, s, "bz_stream")
			w.View(op, s, "bz_stream").Store64(76, 0)
		}) && ok
		if n := w.B.Live(""); n != 0 {
			fmt.Printf("   FAIL %s leak check: %d handles live\n", b.name, n)
			ok = false
		} else {
			fmt.Printf("   ok   %s leak check: no handle live; locks held %v\n", b.name, w.B.Held())
		}
	}
	return ok
}

// ---------------------------------------------------------------------------------------------------------------
// the mixed program

// sideForms is the Scheme text of the bound.side unit of the program's text: its :forms string.
func sideForms(text string) (string, error) {
	i := strings.Index(text, "bound.side")
	if i < 0 {
		return "", fmt.Errorf("no bound.side")
	}
	j := strings.Index(text[i:], ":forms \"")
	if j < 0 {
		return "", fmt.Errorf("bound.side has no :forms")
	}
	s := text[i+j+len(":forms "):]
	k := 1
	for ; k < len(s); k++ {
		if s[k] == '\\' {
			k++
			continue
		}
		if s[k] == '"' {
			break
		}
	}
	return strconv.Unquote(s[:k+1])
}

// flatUnit is the program's flat unit: its first unit, which must be C's.
func flatUnit(text string) (string, error) {
	if !strings.HasPrefix(text, "(core/unit {") || !strings.Contains(text[:strings.Index(text, "\n")], ":crop :c ") {
		return "", fmt.Errorf("the program's first unit is no flat unit")
	}
	end := strings.Index(text, "\n(core/unit ")
	if end < 0 {
		return "", fmt.Errorf("the program has one unit")
	}
	return text[:end+1], nil
}

// toScheme is an import's result as a Scheme value.
func toScheme(t string, x any) any {
	switch v := x.(type) {
	case string:
		return scm.Str(v)
	case bool:
		return v
	case int64:
		return v
	}
	_ = t
	return x
}

// fromScheme is a Scheme value as an interface value of type t.
func fromScheme(name, t string, x any) any {
	switch {
	case t == "string":
		if s, isStr := x.(*scm.String); isStr {
			return string(s.R)
		}
	case t == "bytes" || t == "(pinned bytes)":
		if b, isBV := x.(*scm.Bytevector); isBV {
			return b.B
		}
	case strings.HasPrefix(t, "(borrow ") || strings.HasPrefix(t, "(own "):
		return x
	case t == "bool":
		return x != false
	default:
		if n, isInt := x.(int64); isInt {
			return n
		}
	}
	panic(fmt.Sprintf("%s: a %T is no %s", name, x, t))
}

func runMixed(path, via string, controls bool) bool {
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	text := string(raw)
	side, err := sideForms(text)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	b := corebound.NewBoundary()
	var w *corebound.World
	switch via {
	case "unit":
		u, err := flatUnit(text)
		if err == nil {
			w, err = corebound.OpenUnit("mixed", u, b)
		}
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return false
		}
	case "nodes":
		nodes, err := os.ReadFile(strings.TrimSuffix(path, ".core") + ".nodes")
		if err == nil {
			w, err = corebound.OpenNodes("mixed", string(nodes), b)
		}
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return false
		}
	default:
		fmt.Fprintln(os.Stderr, "boundrun: no world", via)
		return false
	}
	mx := corebound.NewMixed(w)
	m := scm.NewM()
	// the export: C's scm_apply1 answered by the Scheme procedure its borrow handle holds
	mx.X_scm_apply1(func(args []any) any { return m.Call(args[0], args[1]) })
	// the imports: each a Scheme primitive of its name, its arguments and result converted by its signature
	for _, name := range mx.Imports() {
		name := name
		ps, rs := mx.Sig(name)
		scm.Def(name, len(ps), len(ps), func(a []any) any {
			args := make([]any, len(a))
			for i, x := range a {
				args[i] = fromScheme(name, ps[i], x)
			}
			r := mx.Invoke(name, args)
			if len(rs) == 0 {
				return scm.Unspec
			}
			return toScheme(rs[0], r)
		})
	}
	b.Acquire(op, "scheme/machine")
	for _, f := range scm.ReadAllString(side) {
		m.Eval(f)
	}
	scm.FlushAll()
	if !controls {
		return true
	}
	ok := true
	ok = control("borrow-after-call", "used after its call returned", func() { mx.I_c_use_kept(5) }) && ok
	ok = control("lone-surrogate", "a lone surrogate U+D800 at byte 5 of a string for scheme, which requires Unicode scalar values",
		func() { mx.I_c_greeting(1) }) && ok
	ok = control("own-freed-twice", "own handle", func() {
		h := w.NewPin([]byte("abc"))
		b.Drop(op, h, "pin")
		b.Drop(op, h, "pin")
	}) && ok
	ok = control("borrow-dropped", "cannot be dropped", func() {
		b.Enter()
		defer b.Leave()
		b.Drop(op, b.Lend(op, "proc", "x", 0, 0), "proc")
	}) && ok
	ok = control("lock-not-held", "called without lock scheme/machine held", func() {
		b.Release(op, "scheme/machine")
		defer b.Acquire(op, "scheme/machine")
		mx.I_c_adler([]byte("x"))
	}) && ok
	ok = control("lock-order", "acquires lock scheme/machine (order 1) while holding c/thread (order 2)", func() {
		b.Release(op, "scheme/machine")
		b.Acquire(op, "c/thread")
		defer func() { b.Release(op, "c/thread"); b.Acquire(op, "scheme/machine") }()
		b.Acquire(op, "scheme/machine")
	}) && ok
	// after the traps, the program goes on: the boundary's state restored by each call's return
	if r := mx.I_c_map_sum(m.Eval(scm.ReadAllString("(lambda (x) x)")[0]), 4); r != 10 {
		fmt.Printf("   FAIL after the controls: c_map_sum gave %d, not 10\n", r)
		ok = false
	} else {
		fmt.Printf("   ok   after the controls: c_map_sum of the identity over 1..4 is 10\n")
	}
	if n := b.Live(""); n != 0 {
		fmt.Printf("   FAIL leak check: %d handles live\n", n)
		ok = false
	} else {
		fmt.Printf("   ok   leak check: no handle live after the controls; locks held %v\n", b.Held())
	}
	return ok
}
