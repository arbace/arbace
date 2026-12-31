package main

import (
	"bytes"
	"encoding/binary"
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"
	"unsafe"
)

// fake stands in for the framework: each hv_vcpu_run takes the next of `script`, made-up exits as the documentation and the architecture's manual
// describe them, and `after` looks at what the monitor did with it. It writes its answers where the C functions would, through the addresses given.
type fake struct {
	t       *testing.T
	x       [35]uint64
	sys     map[uint16]uint64
	exit    exitInfo
	script  []event
	ran     int
	pending uint64 // what set_pending_interrupt said last
	mask    uint64 // and set_vtimer_mask
	fail    map[string]uint32
	lacks   map[string]bool
	calls   map[string]int
	kicked  chan struct{}
	stuck   bool // the processor doesn't come back when asked
	no      string
}

type event struct {
	info   exitInfo
	before func(f *fake)
	after  func(f *fake)
}

func (f *fake) open() string      { return f.no }
func (f *fake) has(n string) bool { return !f.lacks[n] }
func at[T any](a uintptr) *T      { return *(**T)(unsafe.Pointer(&a)) }
func (f *fake) arity(a []uintptr, n int) {
	if len(a) != n {
		f.t.Errorf("%d arguments, not %d", len(a), n)
	}
}

func (f *fake) call(n string, a ...uintptr) uint64 {
	const junk = 0xabcdef0100000000 // the upper half says nothing
	if n != "hv_vcpus_exit" {
		f.calls[n]++
	}
	if r := f.fail[n]; r != 0 {
		return junk | uint64(r)
	}
	switch n {
	case "hv_vm_config_get_max_ipa_size":
		f.arity(a, 1)
		*at[uint32](a[0]) = 40
	case "hv_vm_config_get_el2_supported":
		f.arity(a, 1)
		*at[uint8](a[0]) = 0
	case "hv_vm_create":
		f.arity(a, 1)
		if a[0] != 0 {
			return 0xfae94003
		}
	case "hv_vm_destroy":
		f.arity(a, 0)
	case "sys_dcache_flush", "sys_icache_invalidate":
		f.arity(a, 2)
	case "hv_vm_map":
		f.arity(a, 4)
		if a[0]%16384 != 0 || a[1]%16384 != 0 || a[2]%16384 != 0 || a[3] != 7 {
			return 0xfae94003
		}
	case "hv_vcpu_create":
		f.arity(a, 3)
		*at[uint64](a[0]) = 5
		*at[*exitInfo](a[1]) = &f.exit
	case "hv_vcpu_get_reg", "hv_vcpu_set_reg", "hv_vcpu_get_sys_reg", "hv_vcpu_set_sys_reg":
		f.arity(a, 3)
		if a[0] != 5 {
			return 0xfae94003
		}
		switch n {
		case "hv_vcpu_get_reg":
			*at[uint64](a[2]) = f.x[a[1]]
		case "hv_vcpu_set_reg":
			f.x[a[1]] = uint64(a[2])
		case "hv_vcpu_get_sys_reg":
			*at[uint64](a[2]) = f.sys[uint16(a[1])]
		default:
			f.sys[uint16(a[1])] = uint64(a[2])
		}
	case "hv_vcpu_set_vtimer_mask":
		f.arity(a, 2)
		f.mask = uint64(a[1])
	case "hv_vcpu_set_pending_interrupt":
		f.arity(a, 3)
		if a[1] != 0 {
			return 0xfae94003
		}
		f.pending = uint64(a[2])
	case "hv_vcpus_exit":
		f.arity(a, 2)
		if *at[uint64](a[0]) != 5 || a[1] != 1 {
			return 0xfae94003
		}
		if !f.stuck {
			close(f.kicked)
		}
	case "hv_vcpu_run":
		f.arity(a, 1)
		if f.ran > 0 && f.script[f.ran-1].after != nil {
			f.script[f.ran-1].after(f)
		}
		if f.ran == len(f.script) { // the guest computes without an end
			<-f.kicked
			f.exit = exitInfo{}
			return junk
		}
		e := f.script[f.ran]
		f.ran++
		f.exit = e.info
		if e.before != nil {
			e.before(f)
		}
	default:
		f.t.Errorf("the monitor calls %s", n)
	}
	return junk
}

const (
	valid = 1 << 24
	isw   = 1 << 6
	sf    = 1 << 15
	sse   = 1 << 21
)

func size(n uint64) uint64 { return n << 22 }
func reg(n uint64) uint64  { return n << 16 }
func dabt(iss, a uint64) exitInfo {
	return exitInfo{reason: 1, syndrome: 0x24<<26 | 1<<25 | iss, pa: a}
}
func exc(ec, iss uint64) exitInfo { return exitInfo{reason: 1, syndrome: ec<<26 | 1<<25 | iss} }

var off = event{info: exc(0x16, 0), before: func(f *fake) { f.x[0] = 0x84000008 }}

// is checks a register and that the pc moved on by `by`.
func is(r int, v, by uint64) func(*fake) {
	pc := uint64(0)
	return func(f *fake) {
		f.t.Helper()
		if f.x[r] != v {
			f.t.Errorf("exit %d: x%d is %#x, not %#x", f.ran, r, f.x[r], v)
		}
		if pc = f.x[regPC]; pc != 0x40200000+by {
			f.t.Errorf("exit %d: the pc is %#x, not %#x", f.ran, pc, 0x40200000+by)
		}
	}
}

func from(r int, v uint64) func(*fake) { return func(f *fake) { f.x[r], f.x[regPC] = v, 0x40200000 } }

// program is an ELF file with one segment.
func program(t *testing.T, change func(b []byte)) string {
	b := make([]byte, 0x1000+8)
	copy(b, "\x7fELF\x02\x01\x01")
	le := binary.LittleEndian
	le.PutUint16(b[16:], 2)
	le.PutUint16(b[18:], 183)
	le.PutUint32(b[20:], 1)
	le.PutUint64(b[24:], 0x40200000)
	le.PutUint64(b[32:], 64)
	le.PutUint16(b[52:], 64)
	le.PutUint16(b[54:], 56)
	le.PutUint16(b[56:], 1)
	le.PutUint16(b[58:], 64)
	le.PutUint32(b[64:], 1)
	le.PutUint32(b[68:], 5)
	for i, v := range []uint64{0x1000, 0x40200000, 0x40200000, 8, 0x100, 0x1000} {
		le.PutUint64(b[72+8*i:], v)
	}
	copy(b[0x1000:], "GUESTGST")
	if change != nil {
		change(b)
	}
	n := filepath.Join(t.TempDir(), "guest")
	if err := os.WriteFile(n, b, 0o644); err != nil {
		t.Fatal(err)
	}
	return n
}

type outcome struct {
	status   int
	out, err string
	f        *fake
}

func play(t *testing.T, guest string, script []event, change func(f *fake)) outcome {
	f := &fake{t: t, sys: map[uint16]uint64{0xc000: 0x611f0000}, script: script, fail: map[string]uint32{}, lacks: map[string]bool{}, calls: map[string]int{},
		kicked: make(chan struct{}), pending: 9, mask: 9}
	if guest == "" {
		guest = program(t, nil)
	}
	var o, e bytes.Buffer
	api, console, report, limit, grace = f, &o, &e, 60*time.Millisecond, 60*time.Millisecond
	if change != nil {
		change(f)
	}
	st := run([]string{guest})
	return outcome{st, o.String(), e.String(), f}
}

func (o outcome) wants(t *testing.T, status int, words ...string) {
	t.Helper()
	if o.status != status {
		t.Errorf("status %d, not %d\n%s", o.status, status, o.err)
	}
	for _, w := range words {
		if !strings.Contains(o.err, w) {
			t.Errorf("the report lacks %q:\n%s", w, o.err)
		}
	}
}

// hv_vcpu_exit_t in Apple's documentation: a reason of 32 bits, and a structure of three 64-bit numbers.
func TestLayout(t *testing.T) {
	var e exitInfo
	if o := [5]uintptr{unsafe.Offsetof(e.reason), unsafe.Offsetof(e.syndrome), unsafe.Offsetof(e.va), unsafe.Offsetof(e.pa), unsafe.Sizeof(e)}; o != [5]uintptr{0, 8, 16, 24, 32} {
		t.Error(o)
	}
}

// Every kind of exit that the monitor handles, one after the other, with what it must have done before the next run.
func TestExits(t *testing.T) {
	d := func(iss, a uint64) exitInfo { return dabt(valid|iss, a) }
	quiet := func(want uint64) func(*fake) {
		return func(f *fake) {
			f.t.Helper()
			if f.pending != want {
				f.t.Errorf("exit %d: the interrupt's line is %d, not %d", f.ran, f.pending, want)
			}
		}
	}
	both := func(a, b func(*fake)) func(*fake) { return func(f *fake) { a(f); b(f) } }
	l := []event{
		{d(isw|size(0)|reg(1), 0x09000000), from(1, 0xffffff41), is(1, 0xffffff41, 4)}, // strb: "A"
		{d(isw|size(2)|reg(31), 0x09000000), func(f *fake) { f.x[regPC] = 0x40200044 }, func(f *fake) { // str wzr: a zero byte, not the pc's
			if f.x[regPC] != 0x40200048 {
				f.t.Errorf("str wzr: the pc is %#x", f.x[regPC])
			}
		}},
		{d(size(0)|reg(2), 0x09000018), from(2, 5), is(2, 0x90, 4)}, // ldrb w2
		{d(size(0)|sse|sf|reg(2), 0x09000018), from(2, 5), is(2, 0xffffffffffffff90, 4)},
		{d(size(0)|sse|reg(2), 0x09000018), from(2, 5), is(2, 0xffffff90, 4)},
		{d(size(1)|sse|sf|reg(2), 0x09000018), from(2, 5), is(2, 0x90, 4)},
		{d(size(3)|sf|reg(3), 0x08000004), from(3, 5), is(3, 0, 4)},                  // the distributor
		{d(size(2)|reg(31), 0x09000018), from(30, 5), is(30, 5, 4)},                  // ldr wzr
		{d(size(2)|reg(4), 0x0801000c), from(4, 5), is(4, 1023, 4)},                  // nothing waits
		{d(isw|size(2)|reg(5), 0x08010000), from(5, 1), both(is(5, 1, 4), quiet(0))}, // the interface switched on
		{exitInfo{reason: 0}, from(6, 1), is(6, 1, 0)},                               // cancelled by nobody
		{exitInfo{reason: 2}, from(6, 1), both(is(6, 1, 0), quiet(1))},               // the timer
		{exitInfo{reason: 0}, from(6, 1), quiet(1)},                                  // said again before each run
		{d(size(2)|reg(4), 0x0801000c), from(4, 5), both(is(4, 27, 4), quiet(0))},    // taken
		{d(size(2)|reg(4), 0x0801000c), from(4, 5), is(4, 1023, 4)},                  // only once
		{info: d(isw|size(2)|reg(4), 0x08010010), before: func(f *fake) { from(4, 27)(f); f.mask = 1 }, after: func(f *fake) {
			if f.mask != 0 {
				f.t.Error("the timer stays masked")
			}
			quiet(0)(f)
		}},
		{exc(0x01, 0), from(7, 1), is(7, 1, 4)},                                   // wfi
		{exc(0x18, 2<<20|4<<17|0<<14|1<<10|31<<5|3<<1), from(7, 1), is(7, 1, 4)},  // msr osdlr_el1, xzr
		{exc(0x18, 2<<20|4<<17|0<<14|1<<10|8<<5|1<<1|1), from(8, 1), is(8, 0, 4)}, // mrs x8, oslsr_el1
		{exc(0x16, 0), from(0, 0x84000000), is(0, 0x10001, 0)},                    // PSCI's version
		{exc(0x16, 0), from(0, 0x84000099), is(0, 0xffffffffffffffff, 0)},         // unknown
		off,
	}
	o := play(t, "", l, nil)
	o.wants(t, 0, "4  a store to a device", "9  a load from a device", "the system register s2_0_c1_c3_4, written", "the system register s2_0_c1_c1_4, read as 0",
		"1  wfi or wfe", "2  cancelled", "1  the timer rang", "hvc 0x84000099", "the guest switched the machine off", "midr_el1 00000000611f0000",
		"the largest guest address: 40 bits")
	if o.out != "A\x00" {
		t.Errorf("the console: %q", o.out)
	}
	if o.f.ran != len(l) {
		t.Errorf("%d exits of %d", o.f.ran, len(l))
	}
	if string(memory[0x200000:0x200008]) != "GUESTGST" || memory[0x200008] != 0 {
		t.Error("the guest isn't in its memory")
	}
	if o.f.sys[0xc080] != 0x30d00800 || o.f.sys[0xc005] != 0x80000000 || o.f.x[34] != 0x3c5 {
		t.Error("the processor's state at the start")
	}
}

// Each thing that the program can stop at, by its words.
func TestStops(t *testing.T) {
	one := func(i exitInfo) []event { return []event{{info: i}} }
	for _, c := range []struct {
		name   string
		script []event
		words  string
	}{
		{"load nowhere", one(dabt(valid|size(2), 0x0a000000)), "STOPPED: a load from 0xa000000, where nothing is"},
		{"store nowhere", []event{{info: dabt(valid|isw|size(2)|reg(3), 0x40)}}, "STOPPED: a store of 0x0 to 0x40, where nothing is"},
		{"no syndrome", one(dabt(0, 0x09000000)), "whose instruction the processor doesn't describe"},
		{"class", one(exc(0x20, 6)), "STOPPED: an exception of class 0x20 that the monitor doesn't know\nthe last exit: reason 1, syndrome 0x82000006"},
		{"reason", one(exitInfo{reason: 3}), "STOPPED: an exit whose reason the monitor doesn't know\nthe last exit: reason 3"},
		{"time", nil, "STOPPED: 60ms are over"},
	} {
		t.Run(c.name, func(t *testing.T) {
			play(t, "", c.script, nil).wants(t, 1, c.words, "  pc 0000000040200000", "  esr_el1 ")
		})
	}
	t.Run("console", func(t *testing.T) {
		l := make([]event, most+1)
		for i := range l {
			l[i].info = dabt(valid|isw, 0x09000000)
		}
		play(t, "", l, func(f *fake) { limit = time.Hour }).wants(t, 1, "STOPPED: the guest sent more than 65536 bytes")
	})
	t.Run("stuck", func(t *testing.T) {
		left := make(chan int, 1)
		quit = func(n int) { left <- n; close(api.(*fake).kicked) }
		defer func() { quit = os.Exit }()
		o := play(t, "", nil, func(f *fake) { f.stuck = true })
		o.wants(t, 1, "the processor didn't come back; hv_vcpus_exit said: <nil>")
		if n := <-left; n != 3 {
			t.Errorf("status %d", n)
		}
	})
}

// Each call of the framework refused, and each absent: the report names it and what was wrong.
func TestRefusals(t *testing.T) {
	l := func() []event { return []event{{info: exitInfo{reason: 2}}, {info: exc(0x01, 0)}, off} }
	play1 := func(t *testing.T, ch func(f *fake)) outcome { return play(t, "", l(), ch) }
	o := play1(t, nil)
	o.wants(t, 0)
	soft := map[string]string{"hv_vm_config_get_max_ipa_size": "the largest guest address: hv_vm_config_get_max_ipa_size", "hv_vm_config_get_el2_supported": "a machine inside the machine: hv_vm_config_get_el2_supported",
		"hv_vcpu_get_sys_reg": "midr_el1: hv_vcpu_get_sys_reg", "sys_dcache_flush": "", "sys_icache_invalidate": ""}
	for n := range o.f.calls {
		w, ok := soft[n]
		st := 0
		if !ok {
			w, st = n, 1
		}
		t.Run(n, func(t *testing.T) {
			if w != "" {
				s := play1(t, func(f *fake) { f.fail[n] = 0xfae94007 })
				s.wants(t, st, w, ": 0xfae94007 HV_DENIED (is the program signed")
				if st == 1 {
					s.wants(t, st, "STOPPED: "+n)
				}
				play1(t, func(f *fake) { f.fail[n] = 0xfae94123 }).wants(t, st, w, ": 0xfae94123 (no name known for it)")
			}
			play1(t, func(f *fake) { f.lacks[n] = true }).wants(t, st, n+": this macOS has no function of that name")
		})
	}
	play1(t, func(f *fake) { f.no = "dlopen of X: no" }).wants(t, 1, "STOPPED: dlopen of X: no")
	if len(o.f.calls) != 14 {
		t.Errorf("%d functions called: %v", len(o.f.calls), o.f.calls)
	}
}

func TestGuestFiles(t *testing.T) {
	le := binary.LittleEndian
	for _, c := range []struct {
		name, words string
		change      func(b []byte)
	}{
		{"machine", "not a program for arm64", func(b []byte) { b[18] = 62 }},
		{"low", "a segment at 0x3fff0000", func(b []byte) { le.PutUint64(b[88:], 0x3fff0000) }},
		{"high", "a segment at 0x40ffffff", func(b []byte) { le.PutUint64(b[88:], 0x40ffffff) }},
		{"huge", "outside the memory", func(b []byte) { le.PutUint64(b[104:], ^uint64(0)) }},
		{"short", "its segment at 0x40200000", func(b []byte) { le.PutUint64(b[72:], 0x1004) }},
		{"entry", "entry 0x7", func(b []byte) { le.PutUint64(b[24:], 7) }},
		{"none", "0 segments", func(b []byte) { b[64] = 4 }},
	} {
		t.Run(c.name, func(t *testing.T) { play(t, program(t, c.change), nil, nil).wants(t, 1, "STOPPED: the guest", c.words) })
	}
	play(t, program(t, func(b []byte) { // the headers' segment, below the memory, is passed over
		copy(b[120:176], b[64:120])
		b[56] = 2
		b[68] = 4
		for i, v := range []uint64{0, 0x200000, 0x200000, 288, 288} {
			le.PutUint64(b[72+8*i:], v)
		}
	}), []event{off}, nil).wants(t, 0)
	play(t, "/no/such/file", nil, nil).wants(t, 1, "STOPPED: the guest /no/such/file")
}

func TestSignCheck(t *testing.T) {
	play(t, "sign-check", nil, nil).wants(t, 0, "hv_vm_create: ok", "the framework takes the program's signature", "hv_vm_destroy: ok")
	play(t, "sign-check", nil, func(f *fake) { f.fail["hv_vm_create"] = 0xfae94007 }).wants(t, 1, "hv_vm_create: failed", "HV_DENIED")
	var e bytes.Buffer
	report = &e
	if st := run(nil); st != 2 || fmt.Sprint(&e) == "" {
		t.Error("no usage")
	}
	api = nil
	if st := run([]string{"x"}); st != 1 {
		t.Error("no word that this isn't macOS")
	}
}
