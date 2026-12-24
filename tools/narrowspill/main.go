// Command narrowspill finds, in a Go executable, the registers that gc spilled narrower than the value they held and
// read back wide: the class of miscompiles of go1.27's narrow types (a register whose bits above its SSA type's width
// are trusted, spilled and restored at the type's width). It fails on shapes shuffle and split, by function name, and
// prints shape sign, which only the source can judge, without failing.
//
//	narrowspill [-v] EXE
//
// EXE is an ELF or Mach-O executable for amd64 or arm64, built by gc; its line table names the functions, so a stripped
// one will do. Only the machine code is read; EXE is mapped, never run.
//
// # The rule
//
// A reload is a load of 1, 2 or 4 bytes from a slot of the stack into a register; it fills the bits above by zeros, or
// by the sign. A hit is a reload with all three of:
//
//	demanded   some instruction the reload reaches reads a bit above the slot's width, or a bit made from one: a wide
//	           compare, test, store, shift, division, address, conversion; on amd64, where gc computes narrow types
//	           in 32 bits, a 64-bit sum too. Bits are followed through copies, arithmetic
//	           and masks, into a called function's register parameters and out to the callers of a function that
//	           returns one. A bit that is masked off, shifted out or overwritten is not demanded.
//	lost       some definition that reaches the slot's store left in the stored register bits above the width that
//	           differ from those the reload fills in (loaded or computed wide, or sign-extended where the reload
//	           fills zeros). The definitions are found backwards over the function's jumps, not by nearness.
//	placed     a wide definition alone proves nothing: a narrow variable gc keeps in memory is stored from a wide
//	           register and loaded with its extension just so. The three have one of the shapes gc's faults make:
//	           shuffle  store and reload stand in one run of moves, the stored register overwritten in between: the
//	                    moves at the end of a block, which took a narrow phi's slot for a copy of the wide value.
//	                    Not when the function computes the slot's address: that is a variable in memory, no spill
//	           split    amd64: the definition is a load from memory wider than the slot, and the demand a compare of
//	                    that load's width in the same function: a compare with memory, split, the load typed narrow
//	           sign     arm64: the definition is a sign extension from the slot's width or less, the reload fills
//	                    zeros: an extension dropped because its operand's register held one already. A constant's
//	                    register is no extension
//
// A compare of a sign-extended value with a constant that no reload could confuse (equal or unsigned, the constant
// below the slot's sign bit) has the same outcome either way, and is no demand.
//
// # What it does not see
//
// Shape sign cannot be told from a right program that widens, without sign, an unsigned value made from a narrower
// signed one and spilled (uint64(uint32(x)) of an int16 x): gc drops that extension too, after the reload, and the
// code is the same; only the source tells which was meant. In random programs full of conversions one sign hit in 46
// was a wrong answer. The other two have such twins in narrow variables kept in memory (a field of a variable, say, of
// which only the variable's address is computed): rare in optimized code, common with -N, for which the scan is not
// meant. So a hit is to be read, not trusted, and the scan is no proof that a program is right. A spill slot passes for
// a variable, and a shuffle there is missed, when it begins where a variable ends whose end address is computed, and when
// a local of size zero has its offset (gc pads such a local only after one that holds pointers) and its address is
// computed. The summary counts the shuffles passed as variables, and -v lists them, so that they can be read. It does
// not follow an indirect call or a jump table; how many demands ended there, or in a result whose function no direct
// call names, is in the summary (unfollowed). That is why shape sign is printed and never fails.
//
// riscv64 is not covered: the tool reads amd64 and arm64 alone, and refuses another machine's executable (status 2). gc
// has a fault of this class there too, P4, read in its rules and in the assembly it prints, never run:
// (Eq64 x y) => (SEQZ (SUB <x.Type> x y)) gives the 64-bit difference the type of x, narrow when x is a bool or a mask
// gc dropped, and a spill then keeps only its low bits: two values that differ above them compare equal.
//
// Exit status 0 when there is no hit of shapes shuffle and split, 1 when there is one, 2 on an error (no function, no reload judged included).
package main

import (
	"bytes"
	"debug/elf"
	"debug/macho"
	"encoding/binary"
	"flag"
	"fmt"
	"os"
	"runtime"
	"sort"
	"strings"
	"sync"
	"syscall"
)

type exe struct {
	arch  string
	text  []byte
	base  uint64 // text's address
	entry []uint64
	pcln  []byte
	names uint64
	funcs uint64
	foff  []uint32
}

func sections(path string) (arch string, taddr, toff, tsize, poff, psize uint64, err error) {
	if f, e := elf.Open(path); e == nil {
		defer f.Close()
		switch f.Machine {
		case elf.EM_AARCH64:
			arch = "arm64"
		case elf.EM_X86_64:
			arch = "amd64"
		default:
			err = fmt.Errorf("%s: ELF machine %v, neither amd64 nor arm64", path, f.Machine)
			return
		}
		t, p := f.Section(".text"), f.Section(".gopclntab")
		if t == nil || p == nil {
			err = fmt.Errorf("%s: no .text or .gopclntab: not a Go executable", path)
			return
		}
		return arch, t.Addr, t.Offset, t.Size, p.Offset, p.Size, nil
	}
	f, e := macho.Open(path)
	if e != nil {
		err = fmt.Errorf("%s: neither ELF nor Mach-O", path)
		return
	}
	defer f.Close()
	switch f.Cpu {
	case macho.CpuArm64:
		arch = "arm64"
	case macho.CpuAmd64:
		arch = "amd64"
	default:
		err = fmt.Errorf("%s: Mach-O CPU %v, neither amd64 nor arm64", path, f.Cpu)
		return
	}
	t, p := f.Section("__text"), f.Section("__gopclntab")
	if t == nil || p == nil {
		err = fmt.Errorf("%s: no __text or __gopclntab: not a Go executable", path)
		return
	}
	return arch, t.Addr, uint64(t.Offset), t.Size, uint64(p.Offset), p.Size, nil
}

func open(path string) (*exe, error) {
	arch, taddr, toff, tsize, poff, psize, err := sections(path)
	if err != nil {
		return nil, err
	}
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	st, err := f.Stat()
	if err != nil {
		return nil, err
	}
	if toff+tsize > uint64(st.Size()) || poff+psize > uint64(st.Size()) {
		return nil, fmt.Errorf("%s: a section ends past the file", path)
	}
	m, err := syscall.Mmap(int(f.Fd()), 0, int(st.Size()), syscall.PROT_READ, syscall.MAP_PRIVATE)
	if err != nil {
		return nil, err
	}
	e := &exe{arch: arch, text: m[toff : toff+tsize], base: taddr, pcln: m[poff : poff+psize]}
	// the line table's header (runtime.pcHeader): magic u32, 0 0 quantum ptrsize, then words: functions, files, the
	// text's start, and the offsets of names, compilation units, files, pc data and the functions' table
	if len(e.pcln) < 72 || binary.LittleEndian.Uint32(e.pcln) != 0xfffffff1 || e.pcln[7] != 8 {
		return nil, fmt.Errorf("%s: a line table of another Go version", path)
	}
	q := func(k int) uint64 { return binary.LittleEndian.Uint64(e.pcln[8+8*k:]) }
	n, start := q(0), q(2)
	if start == 0 {
		start = taddr
	}
	e.names, e.funcs = q(3), q(7)
	if e.funcs+8*n+4 > psize {
		return nil, fmt.Errorf("%s: the functions' table ends past the line table", path)
	}
	for i := uint64(0); i <= n; i++ {
		e.entry = append(e.entry, start+uint64(binary.LittleEndian.Uint32(e.pcln[e.funcs+8*i:])))
		if i < n {
			e.foff = append(e.foff, binary.LittleEndian.Uint32(e.pcln[e.funcs+8*i+4:]))
		}
	}
	if n == 0 {
		return nil, fmt.Errorf("%s: no function", path)
	}
	return e, nil
}

func (e *exe) name(i int) string {
	o := e.names + uint64(binary.LittleEndian.Uint32(e.pcln[e.funcs+uint64(e.foff[i])+4:]))
	return string(e.pcln[o : o+uint64(bytes.IndexByte(e.pcln[o:], 0))])
}

func (e *exe) find(pc uint64) int {
	i := sort.Search(len(e.entry), func(k int) bool { return e.entry[k] > pc }) - 1
	if i < 0 || i >= len(e.foff) {
		return -1
	}
	return i
}

func (e *exe) code(i int) []byte {
	lo, hi := e.entry[i]-e.base, e.entry[i+1]-e.base
	if hi > uint64(len(e.text)) {
		hi = uint64(len(e.text))
	}
	if lo >= hi {
		return nil
	}
	return e.text[lo:hi]
}

// taint is the bits of each register that are not what the program meant; pure has a register that only copies of the
// reload reached
type taint struct {
	bits [32]uint64
	pure uint32
}

func (t *taint) set(r int, m uint64, pure bool) {
	t.bits[r] = m
	t.pure &^= 1 << r
	if pure {
		t.pure |= 1 << r
	}
}

func (t *taint) any() bool { return t.bits != [32]uint64{} }

// join adds o to t, and says whether t changed
func (t *taint) join(o *taint) bool {
	ch := false
	for r, m := range o.bits {
		if m == 0 {
			continue
		}
		if t.bits[r] == 0 {
			t.pure = t.pure&^(1<<r) | o.pure&(1<<r)
		} else if t.pure>>r&1 == 1 && o.pure>>r&1 == 0 {
			t.pure &^= 1 << r
			ch = true
		}
		if m&^t.bits[r] != 0 {
			t.bits[r] |= m
			ch = true
		}
	}
	return ch
}

// up is the bits a carry can reach from m
func up(m uint64) uint64 {
	if m == 0 {
		return 0
	}
	return ^uint64(0) << tz(m)
}

func tz(m uint64) int {
	n := 0
	for m&1 == 0 {
		m >>= 1
		n++
	}
	return n
}

func ones(n int) uint64 {
	if n >= 64 {
		return ^uint64(0)
	}
	return 1<<n - 1
}

// state is what a definition left above a width: zx (sx) is the least width from which the register is known to be the
// zero (sign) extension; 65 when it is not known to be one
// load is the width of a load from memory that is all the definition is, 0 when it is not one
// konst says that it is a constant's
type state struct {
	zx, sx, load int
	konst        bool
}

var wide = state{zx: 65, sx: 65}

// constant is the state a register holding k is in
func constant(k uint64) state {
	st := state{konst: true}
	for st.zx < 65 && k&^ones(st.zx) != 0 {
		st.zx++
	}
	if st.zx == 64 {
		st.zx = 65 // as every 64-bit value
	}
	for st.sx = 1; st.sx < 64 && uint64(int64(k)<<(64-st.sx)>>(64-st.sx)) != k; {
		st.sx++
	}
	if st.sx == 64 {
		st.sx = 65
	}
	return st
}

type slot struct {
	off  int64
	size int
}

func (a slot) overlaps(b slot) bool {
	return a.off < b.off+int64(b.size) && b.off < a.off+int64(a.size)
}

// a flow is how an instruction ends: whether the next follows it, its jump's target, the function it calls
type flow struct {
	next     bool
	jump     uint64
	call     uint64
	isCall   bool
	ret      bool
	indirect bool // a call or a jump whose target the code does not say
}

// code is a function decoded, one processor's instructions behind it
type code interface {
	len() int
	pc(i int) uint64
	flow(i int) flow
	reload(i int) (reg int, s slot, signed, ok bool)   // a load narrower than the register from a slot
	store(i int) (reg int, s slot, ok bool)            // a store of a register to a slot, of any width
	writes(i int) (s slot, ok bool)                    // any write to a slot
	step(i int, t *taint, width int, sext bool) string // t after i; or the demand i makes of a wrong bit
	def(i, reg int) (st state, copies []int, ok bool)  // i's definition of reg: its state, or the registers copied
	address(i int) (off int64, ok bool)                // a stack address computed: off from the stack pointer
	move(i int) (dst int, ok bool)                     // a plain move (dst -1: to the stack)
	args() []int                                       // the registers of integer parameters and results
}

type fn struct {
	code
	i     int
	succs [][]int32
	preds [][]int32
	taken map[int64]bool // the stack addresses the function computes
}

type hit struct {
	name, shape, use string
	store, reload    uint64
	width            int
	fi               int
}

type scan struct {
	e       *exe
	mu      sync.Mutex
	params  map[key]string
	stats   stats
	vars    []hit // the shuffles passed as variables
	pending []pendret
}

type stats struct{ funcs, reloads, demanded, unfollowed, passed, undecoded int }

// a pendret is a reload whose wrong bits a function returns: the callers tell
type pendret struct {
	h    hit
	reg  int
	bits uint64
	sext bool
	w    int
}

func (s *scan) decode(i int) *fn {
	b := s.e.code(i)
	if b == nil {
		return nil
	}
	var c code
	var bad int
	if s.e.arch == "arm64" {
		c = decodeArm64(b, s.e.entry[i])
	} else {
		c, bad = decodeAmd64(b, s.e.entry[i])
	}
	if bad > 0 {
		s.mu.Lock()
		s.stats.undecoded++
		s.mu.Unlock()
	}
	return &fn{code: c, i: i}
}

func (f *fn) at(pc uint64) int {
	i := sort.Search(f.len(), func(k int) bool { return f.pc(k) >= pc })
	if i < f.len() && f.pc(i) == pc {
		return i
	}
	return -1
}

func (f *fn) link() {
	if f.succs != nil {
		return
	}
	n := f.len()
	f.succs, f.preds = make([][]int32, n), make([][]int32, n)
	for i := 0; i < n; i++ {
		fl := f.flow(i)
		add := func(j int) {
			if j >= 0 && j < n {
				f.succs[i] = append(f.succs[i], int32(j))
				f.preds[j] = append(f.preds[j], int32(i))
			}
		}
		if fl.next {
			add(i + 1)
		}
		if fl.jump != 0 {
			add(f.at(fl.jump))
		}
	}
}

// keeps: runtime's functions that leave the registers as they were; what they save is no demand
func keeps(name string) bool {
	return strings.HasPrefix(name, "runtime.gcWriteBarrier") || strings.HasPrefix(name, "runtime.duff")
}

// noreturn: runtime's functions that never return, or save every register
func noreturn(name string) bool {
	return name == "runtime.throw" || name == "runtime.fatal" || name == "runtime.gopanic" || name == "runtime.goexit1" ||
		strings.HasPrefix(name, "runtime.panic") || strings.HasPrefix(name, "runtime.goPanic") ||
		strings.HasPrefix(name, "runtime.morestack")
}

const maxDepth = 4 // of calls followed into

type key [3]uint64

type result struct {
	use        string
	ret        *taint // the wrong bits at a return
	unfollowed bool
	callee     bool // the demand is a called function's
	cut        bool // a call was not followed: too deep, or recursive
}

// demand follows the wrong bits t from before instruction i, and says who first reads one
func (s *scan) demand(f *fn, i int, t taint, width int, sext bool, chain []key) result {
	f.link()
	var r result
	at := map[int32]*taint{}
	var work []int32
	push := func(j int32, t *taint) {
		if o := at[j]; o == nil {
			c := *t
			at[j] = &c
		} else if !o.join(t) {
			return
		}
		work = append(work, j)
	}
	push(int32(i), &t)
	for len(work) > 0 {
		j := work[len(work)-1]
		work = work[:len(work)-1]
		t := *at[j]
		fl := f.flow(int(j))
		target := -1
		if fl.call != 0 {
			target = s.e.find(fl.call)
		} else if fl.jump != 0 && f.at(fl.jump) < 0 {
			target = s.e.find(fl.jump) // a jump out of the function: a tail call
		}
		switch {
		case fl.isCall || target >= 0:
			if fl.indirect || target < 0 {
				for _, a := range f.args() {
					if t.bits[a] != 0 {
						r.unfollowed = true
					}
				}
				continue // no register lives over a call
			}
			name := s.e.name(target)
			if noreturn(name) {
				continue
			}
			if keeps(name) {
				break
			}
			for _, a := range f.args() {
				if t.bits[a] == 0 {
					continue
				}
				u, cut := s.param(target, a, t.bits[a], width, sext && t.pure>>a&1 == 1, chain)
				if u != "" {
					r.use, r.callee = u, true
					return r
				}
				r.cut = r.cut || cut
			}
			continue
		case fl.ret:
			if r.ret == nil {
				r.ret = &taint{}
			}
			o := taint{pure: t.pure}
			for _, a := range f.args() {
				o.bits[a] = t.bits[a]
			}
			r.ret.join(&o)
			continue
		case fl.indirect:
			if t.any() {
				r.unfollowed = true
			}
			continue
		default:
			if u := f.step(int(j), &t, width, sext); u != "" {
				r.use = fmt.Sprintf("%s at %#x", u, f.pc(int(j)))
				return r
			}
		}
		if t.any() {
			for _, k := range f.succs[j] {
				push(k, &t)
			}
		}
	}
	if r.ret != nil && !r.ret.any() {
		r.ret = nil
	}
	return r
}

// param is the demand function i makes of the wrong bits m of its register parameter reg; cut when the answer "none"
// left a call out (it is then not kept: asked from elsewhere it may differ)
func (s *scan) param(i, reg int, m uint64, width int, sext bool, chain []key) (use string, cut bool) {
	k := key{uint64(i)<<8 | uint64(reg), m, uint64(width) << 1}
	if sext {
		k[2] |= 1
	}
	s.mu.Lock()
	use, ok := s.params[k]
	s.mu.Unlock()
	if ok {
		return use, false
	}
	for _, c := range chain {
		if c == k {
			return "", true
		}
	}
	if len(chain) >= maxDepth {
		return "", true
	}
	f := s.decode(i)
	if f == nil {
		return "", false
	}
	var t taint
	t.set(reg, m, sext)
	r := s.demand(f, 0, t, width, sext, append(chain[:len(chain):len(chain)], k))
	if r.use != "" {
		use = fmt.Sprintf("%s in %s", r.use, s.e.name(i))
	}
	if use != "" || !r.cut {
		s.mu.Lock()
		s.params[k] = use
		s.mu.Unlock()
	}
	return use, r.cut
}

// stores is the stores whose value the reload at i of slot sl may read
func (f *fn) stores(i int, sl slot) []int {
	f.link()
	seen := map[int32]bool{}
	var out []int
	work := append([]int32(nil), f.preds[i]...)
	for len(work) > 0 {
		j := work[len(work)-1]
		work = work[:len(work)-1]
		if seen[j] {
			continue
		}
		seen[j] = true
		if w, ok := f.writes(int(j)); ok && w.overlaps(sl) {
			if _, s, ok := f.store(int(j)); ok && s == sl {
				out = append(out, int(j))
			}
			continue
		}
		work = append(work, f.preds[j]...)
	}
	sort.Ints(out)
	return out
}

// defs is the states in which reg may reach instruction i; entry is a parameter's or a result's, of which nothing is known
func (f *fn) defs(i, reg int) []state {
	f.link()
	type at struct {
		j   int32
		reg int
	}
	seen := map[at]bool{}
	var out []state
	var work []at
	back := func(j int32, reg int) {
		if j == 0 {
			out = append(out, wide)
		}
		for _, p := range f.preds[j] {
			work = append(work, at{p, reg})
		}
	}
	back(int32(i), reg)
	for len(work) > 0 {
		a := work[len(work)-1]
		work = work[:len(work)-1]
		if seen[a] {
			continue
		}
		seen[a] = true
		if f.flow(int(a.j)).isCall {
			out = append(out, wide)
			continue
		}
		st, copies, ok := f.def(int(a.j), a.reg)
		switch {
		case !ok:
			back(a.j, a.reg)
		case copies != nil:
			for _, r := range copies {
				back(a.j, r)
			}
		default:
			out = append(out, st)
		}
	}
	return out
}

// shuffled says that store i and reload j stand in one run of moves, the stored register given away in between
func (f *fn) shuffled(i, j, reg int) bool {
	gone := false
	for k := i + 1; k < j; k++ {
		d, ok := f.move(k)
		if !ok {
			return false
		}
		gone = gone || d == reg
	}
	return i < j && gone
}

// variable says that the function computes the slot's address: a variable in memory, never one of regalloc's spill slots
func (f *fn) variable(sl slot) bool {
	if f.taken == nil {
		f.taken = map[int64]bool{}
		for i := 0; i < f.len(); i++ {
			if off, ok := f.address(i); ok {
				f.taken[off] = true
			}
		}
	}
	return f.taken[sl.off]
}

func (s *scan) function(i int) []hit {
	f := s.decode(i)
	if f == nil {
		return nil
	}
	var out, vars []hit
	var nr, nd, nu, np int
	for j := 0; j < f.len(); j++ {
		reg, sl, signed, ok := f.reload(j)
		if !ok {
			continue
		}
		nr++
		if j+1 >= f.len() {
			continue
		}
		w := 8 * sl.size
		var t taint
		t.set(reg, ^ones(w), true)
		r := s.demand(f, j+1, t, w, false, nil)
		if r.unfollowed {
			nu++
		}
		if r.use == "" && r.ret == nil {
			continue
		}
		nd++
		counted := false
	stores:
		for _, k := range f.stores(j, sl) {
			sreg, _, _ := f.store(k)
			shuf := f.shuffled(k, j, sreg)
			vari := shuf && f.variable(sl)
			shuf = shuf && !vari
			for _, st := range f.defs(k, sreg) {
				sext := st.sx <= w && !signed && st.zx > w && !st.konst
				lost := !signed && st.zx > w || signed && st.sx > w && st.zx >= w
				if !lost {
					continue
				}
				if vari && !counted { // a shuffle but for the address: counted, and listed by -v
					counted = true
					np++
					use := r.use
					if use == "" {
						use = "returned"
					}
					vars = append(vars, hit{name: s.e.name(i), fi: i, shape: "variable", use: use, store: f.pc(k), reload: f.pc(j), width: w})
				}
				shape := "split"
				if shuf {
					shape = "shuffle"
				} else if s.e.arch == "arm64" {
					if !sext {
						continue
					}
					shape = "sign"
				} else if !strings.HasPrefix(r.use, fmt.Sprintf("%d-bit compare at ", st.load)) || r.callee {
					continue
				}
				h := hit{name: s.e.name(i), fi: i, shape: shape, use: r.use, store: f.pc(k), reload: f.pc(j), width: w}
				q := r
				if sext {
					if q = s.demand(f, j+1, t, w, true, nil); q.use == "" && q.ret == nil {
						continue
					}
					h.use = q.use
				}
				if q.use == "" {
					s.mu.Lock()
					for _, a := range f.args() {
						if m := q.ret.bits[a]; m != 0 {
							s.pending = append(s.pending, pendret{h, a, m, sext, w})
						}
					}
					s.mu.Unlock()
					continue
				}
				out = append(out, h)
				break stores
			}
		}
	}
	s.mu.Lock()
	s.stats.funcs++
	s.stats.reloads += nr
	s.stats.demanded += nd
	s.stats.unfollowed += nu
	s.stats.passed += np
	s.vars = append(s.vars, vars...)
	s.mu.Unlock()
	return out
}

// each runs do over every function, on two processors
func (s *scan) each(do func(i int) []hit) []hit {
	var mu sync.Mutex
	var out []hit
	next := 0
	var wg sync.WaitGroup
	for p := 0; p < runtime.GOMAXPROCS(0); p++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for {
				mu.Lock()
				lo := next
				next += 64
				mu.Unlock()
				if lo >= len(s.e.foff) {
					return
				}
				for i := lo; i < lo+64 && i < len(s.e.foff); i++ {
					if h := do(i); h != nil {
						mu.Lock()
						out = append(out, h...)
						mu.Unlock()
					}
				}
			}
		}()
	}
	wg.Wait()
	return out
}

// returned asks the callers of the functions that return a wrong bit, and theirs, whether one is read
func (s *scan) returned() []hit {
	var out []hit
	done := map[string]bool{}
	for round := 0; round < maxDepth && len(s.pending) > 0; round++ {
		by := map[uint64][]pendret{}
		for _, p := range s.pending {
			k := fmt.Sprint(p.h.fi, p.reg, p.bits, p.sext, p.h.reload)
			if !done[k] {
				done[k] = true
				by[s.e.entry[p.h.fi]] = append(by[s.e.entry[p.h.fi]], p)
			}
		}
		s.pending = nil
		if len(by) == 0 {
			break
		}
		var mu sync.Mutex
		called := map[uint64]bool{}
		out = append(out, s.each(func(i int) []hit {
			if !callsOne(s.e, i, by) {
				return nil
			}
			f := s.decode(i)
			var out []hit
			for j := 0; j < f.len(); j++ {
				c := f.flow(j).call
				if c == 0 {
					continue
				}
				if by[c] != nil {
					mu.Lock()
					called[c] = true
					mu.Unlock()
				}
				for _, p := range by[c] {
					var t taint
					t.set(p.reg, p.bits, p.sext)
					if j+1 >= f.len() {
						continue
					}
					r := s.demand(f, j+1, t, p.w, p.sext, nil)
					if r.use != "" {
						h := p.h
						h.use = fmt.Sprintf("returned, %s in %s", r.use, s.e.name(i))
						out = append(out, h)
					} else if r.ret != nil {
						s.mu.Lock()
						for _, a := range f.args() {
							if m := r.ret.bits[a]; m != 0 {
								q := p
								q.reg, q.bits, q.h.fi = a, m, i
								s.pending = append(s.pending, q)
							}
						}
						s.mu.Unlock()
					}
				}
			}
			return out
		})...)
		for c, ps := range by {
			if !called[c] { // called by a pointer or an interface alone
				s.stats.unfollowed += len(ps)
			}
		}
	}
	return out
}

// callsOne says, from the bytes alone, whether function i may call one of by's
func callsOne(e *exe, i int, by map[uint64][]pendret) bool {
	b, pc := e.code(i), e.entry[i]
	if e.arch == "arm64" {
		for o := 0; o+4 <= len(b); o += 4 {
			if w := binary.LittleEndian.Uint32(b[o:]); w>>26 == 0x25 {
				if by[pc+uint64(o)+uint64(int64(int32(w<<6)>>6)*4)] != nil {
					return true
				}
			}
		}
		return false
	}
	for o := 0; o+5 <= len(b); o++ {
		if b[o] == 0xE8 && by[pc+uint64(o)+5+uint64(int64(int32(binary.LittleEndian.Uint32(b[o+1:]))))] != nil {
			return true
		}
	}
	return false
}

func order(hits []hit) {
	sort.Slice(hits, func(a, b int) bool {
		x, y := hits[a], hits[b]
		if x.name != y.name {
			return x.name < y.name
		}
		if x.reload != y.reload {
			return x.reload < y.reload
		}
		return x.use < y.use
	})
}

func (h hit) print() {
	fmt.Printf("%s\t%s\tstored %#x, reloaded %#x, %d bits\t%s\n", h.shape, h.name, h.store, h.reload, h.width, h.use)
}

// refused: the shapes a hit of which fails the scan (P1 and P2). A sign hit (P3) is right code 45 times in 46
func refused(shape string) bool { return shape != "sign" }

func main() {
	verbose := flag.Bool("v", false, "print every hit, not one a function, and the shuffles passed as variables")
	flag.Parse()
	if flag.NArg() != 1 {
		fmt.Fprintln(os.Stderr, "usage: narrowspill [-v] EXE")
		os.Exit(2)
	}
	e, err := open(flag.Arg(0))
	if err != nil {
		fmt.Fprintln(os.Stderr, "narrowspill:", err)
		os.Exit(2)
	}
	s := &scan{e: e, params: map[key]string{}}
	hits := s.each(s.function)
	hits = append(hits, s.returned()...)
	order(hits)
	order(s.vars)
	names, reloads, failing := map[string]bool{}, map[uint64]bool{}, map[uint64]bool{}
	// one line a function, and one more for the hits that fail when its first does not
	shown := map[string]bool{}
	for _, h := range hits {
		class := h.name
		if refused(h.shape) {
			failing[h.reload] = true
			class += "\x00refused"
		}
		if *verbose && !reloads[h.reload] || !shown[class] {
			h.print()
		}
		names[h.name], reloads[h.reload], shown[class] = true, true, true
	}
	if *verbose {
		for _, h := range s.vars { // no hits
			h.print()
		}
	}
	st := s.stats
	verdict := "ok"
	if len(failing) > 0 {
		verdict = "FAIL"
	}
	fmt.Printf("narrowspill: %s, %s: %d hits in %d functions, %d of them refused, %d to be read against the source (%d functions, %d reloads judged, %d read wide, %d unfollowed, %d shuffles passed as variables, %d functions with undecoded bytes)\n",
		verdict, e.arch, len(reloads), len(names), len(failing), len(reloads)-len(failing), st.funcs, st.reloads, st.demanded, st.unfollowed, st.passed, st.undecoded)
	if st.reloads == 0 {
		fmt.Fprintln(os.Stderr, "narrowspill: no reload judged: nothing was scanned")
		os.Exit(2)
	}
	if len(failing) > 0 {
		os.Exit(1)
	}
}
