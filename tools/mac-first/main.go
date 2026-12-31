// first GUEST: a virtual processor of Hypervisor.framework (macOS, arm64) runs GUEST, an ELF file for the memory at 0x40000000.
// The machine: 16 MiB of memory, a serial line that sends (a PL011's two registers), as much of a GICv2 as one timer's interrupt needs, PSCI's
// version and power-off. The guest's console is stdout; what the monitor saw is stderr. A guest has 10 seconds.
// first sign-check: makes a machine, runs nothing: whether the framework takes the program's signature.
//
// All that is asked of the framework goes through `api`: on macOS call_darwin_arm64.go, in the checks a stand-in (fake_test.go, soft_test.go).
// The functions' numbers and layouts are as arbace-2026's box had them (box/go/arbace/box/hv/hvf_darwin.ae, regs_arm64.ae at
// f24b1345a3526401bb435204737429e77f9d41b3), which ran on an M2 Max; the code here is new.
package main

import (
	"debug/elf"
	"fmt"
	"io"
	"os"
	"runtime"
	"slices"
	"sync/atomic"
	"syscall"
	"time"
	"unsafe"
)

type binding interface {
	open() string                          // "", or what was wrong
	has(name string) bool                  // whether this macOS has a function of the name
	call(name string, a ...uintptr) uint64 // what the function left in x0
}

var api binding

const (
	ramAt   = 0x40000000
	ramSize = 16 << 20
	most    = 64 << 10 // bytes of console: more is a guest that went astray

	regPC   = 31 // HV_REG_PC
	regCPSR = 34 // HV_REG_CPSR
)

// The system registers' numbers: op0<<14 | op1<<11 | CRn<<7 | CRm<<3 | op2.
const (
	sctlrEL1 = 0xc080
	mpidrEL1 = 0xc005
)

type sysReg struct {
	name string
	n    uintptr
}

var idRegs = []sysReg{{"midr_el1", 0xc000}, {"mpidr_el1", mpidrEL1}, {"id_aa64pfr0_el1", 0xc020}, {"id_aa64pfr1_el1", 0xc021},
	{"id_aa64dfr0_el1", 0xc028}, {"id_aa64dfr1_el1", 0xc029}, {"id_aa64isar0_el1", 0xc030}, {"id_aa64isar1_el1", 0xc031},
	{"id_aa64mmfr0_el1", 0xc038}, {"id_aa64mmfr1_el1", 0xc039}, {"id_aa64mmfr2_el1", 0xc03a}}

var trapRegs = []sysReg{{"esr_el1", 0xc290}, {"elr_el1", 0xc201}, {"far_el1", 0xc300}, {"spsr_el1", 0xc200}, {"vbar_el1", 0xc600}, {"sctlr_el1", sctlrEL1}}

// exitInfo is hv_vcpu_exit_t: the reason in 32 bits, then the exception's syndrome, virtual address and physical address in 64 bits each.
type exitInfo struct {
	reason           uint32
	_                uint32
	syndrome, va, pa uint64
}

type kind struct {
	n     int
	first string
}

// Every place the framework writes to is a package variable: it neither moves nor goes away. Only the monitor's thread touches these, but for `vcpu`
// (written once, before the watch starts) and `timedOut`.
var (
	vcpu     uint64
	exitAt   *exitInfo
	word     uint64
	small    uint32
	flag     uint8
	memory   []byte
	made     bool // the processor is there
	seen     map[string]*kind
	sent     int
	timedOut atomic.Bool
	timerUp  bool // the timer's interrupt waits
	active   bool // the guest has taken it and not ended it

	console io.Writer = os.Stdout
	report  io.Writer = os.Stderr
	limit             = 10 * time.Second
	grace             = 3 * time.Second // for the processor to come back once it was asked to
	quit              = os.Exit
)

func p[T any](x *T) uintptr { return uintptr(unsafe.Pointer(x)) }

func say(f string, a ...any) { fmt.Fprintf(report, f+"\n", a...) }

type stopped string

func stop(f string, a ...any) { panic(stopped(fmt.Sprintf(f, a...))) }

var errors = map[uint32]string{0xfae94001: "HV_ERROR", 0xfae94002: "HV_BUSY", 0xfae94003: "HV_BAD_ARGUMENT", 0xfae94004: "HV_ILLEGAL_GUEST_STATE",
	0xfae94005: "HV_NO_RESOURCES", 0xfae94006: "HV_NO_DEVICE", 0xfae94007: "HV_DENIED (is the program signed with the entitlement?)", 0xfae9400f: "HV_UNSUPPORTED"}

// try calls a function that answers an hv_return_t: 32 bits, the rest of the register says nothing.
func try(s string, a ...uintptr) error {
	if !api.has(s) {
		return fmt.Errorf("%s: this macOS has no function of that name", s)
	}
	r := uint32(api.call(s, a...))
	if r == 0 {
		return nil
	}
	n := errors[r]
	if n == "" {
		n = "(no name known for it)"
	}
	return fmt.Errorf("%s%#x: %#x %s", s, a, r, n)
}

func must(s string, a ...uintptr) {
	if e := try(s, a...); e != nil {
		stop("%v", e)
	}
}

// step is must with a word before and after: when the program ends in the middle, the last line says where.
func step(s string, a ...uintptr) {
	fmt.Fprintf(report, "%s: ", s)
	e := try(s, a...)
	if e != nil {
		say("failed")
		stop("%v", e)
	}
	say("ok")
}

func get(r uintptr) uint64 {
	must("hv_vcpu_get_reg", uintptr(vcpu), r, p(&word))
	return word
}
func set(r uintptr, v uint64) { must("hv_vcpu_set_reg", uintptr(vcpu), r, uintptr(v)) }

// x and setX are the general registers, 31 the zero register.
func x(n uint64) uint64 {
	if n == 31 {
		return 0
	}
	return get(uintptr(n))
}
func setX(n, v uint64) {
	if n != 31 {
		set(uintptr(n), v)
	}
}

// note counts an exit by its kind, and keeps the first one's particulars.
func note(f string, a ...any) {
	n := fmt.Sprintf(f, a...)
	k := seen[n]
	if k == nil {
		k = &kind{first: fmt.Sprintf("reason %d, syndrome %#x, va %#x, pa %#x, pc %#x", exitAt.reason, exitAt.syndrome, exitAt.va, exitAt.pa, get(regPC))}
		seen[n] = k
	}
	k.n++
}

func table() {
	var l []string
	for n := range seen {
		l = append(l, n)
	}
	slices.Sort(l)
	say("the exits by kind, and each kind's first:")
	for _, n := range l {
		say("  %7d  %s: %s", seen[n].n, n, seen[n].first)
	}
}

// registers prints what the processor holds, without stopping at a refusal.
func registers(l []sysReg) {
	for _, r := range l {
		if e := try("hv_vcpu_get_sys_reg", uintptr(vcpu), r.n, p(&word)); e != nil {
			say("  %s: %v", r.name, e)
		} else {
			say("  %s %016x", r.name, word)
		}
	}
}

func state() {
	say("the processor:")
	for r := uintptr(0); r <= regCPSR; r++ {
		if r == 32 || r == 33 { // FPCR, FPSR
			continue
		}
		n := fmt.Sprintf("x%d", r)
		if r == regPC {
			n = "pc"
		} else if r == regCPSR {
			n = "cpsr"
		}
		if e := try("hv_vcpu_get_reg", uintptr(vcpu), r, p(&word)); e != nil {
			say("  %s: %v", n, e)
			break
		}
		say("  %s %016x", n, word)
	}
	registers(trapRegs)
}

// load puts the guest into fresh memory, maps it and says where the guest begins.
func load(path string) uint64 {
	var e error
	memory, e = syscall.Mmap(-1, 0, ramSize, syscall.PROT_READ|syscall.PROT_WRITE, syscall.MAP_ANON|syscall.MAP_PRIVATE)
	if e != nil {
		stop("mmap of %d bytes: %v", ramSize, e)
	}
	if a := p(&memory[0]); a%16384 != 0 {
		stop("mmap gave the address %#x, not on a page of 16 KiB", a)
	}
	f, e := elf.Open(path)
	if e != nil {
		stop("the guest %s: %v", path, e)
	}
	defer f.Close()
	if f.Machine != elf.EM_AARCH64 || f.Type != elf.ET_EXEC {
		stop("the guest %s: %v, %v, not a program for arm64", path, f.Machine, f.Type)
	}
	n := 0
	for _, s := range f.Progs {
		if s.Type != elf.PT_LOAD || s.Memsz == 0 {
			continue
		}
		if s.Off == 0 && s.Flags&elf.PF_X == 0 && s.Paddr+s.Memsz <= ramAt {
			continue // the file's own headers, which our linker gives a segment below the memory: nothing of the guest's
		}
		if s.Paddr < ramAt || s.Paddr-ramAt > ramSize || s.Memsz > ramSize-(s.Paddr-ramAt) || s.Filesz > s.Memsz {
			stop("the guest %s: a segment at %#x of %d bytes, outside the memory", path, s.Paddr, s.Memsz)
		}
		if _, e := io.ReadFull(s.Open(), memory[s.Paddr-ramAt:][:s.Filesz]); e != nil {
			stop("the guest %s: its segment at %#x: %v", path, s.Paddr, e)
		}
		n++
	}
	if n == 0 || f.Entry < ramAt || f.Entry >= ramAt+ramSize {
		stop("the guest %s: %d segments, entry %#x", path, n, f.Entry)
	}
	// The guest begins with its caches off and reads the memory itself: what stands in the host's caches goes there first.
	for _, s := range []string{"sys_dcache_flush", "sys_icache_invalidate"} {
		if api.has(s) {
			api.call(s, p(&memory[0]), ramSize)
			say("%s: called", s)
		} else {
			say("%s: this macOS has no function of that name; going on without", s)
		}
	}
	step("hv_vm_map", p(&memory[0]), ramAt, ramSize, 7) // read 1, write 2, execute 4
	return f.Entry
}

func read(a uint64) uint64 {
	switch a {
	case 0x09000018: // the PL011's flags: nothing to send, nothing received
		return 0x90
	case 0x0801000c: // GICC_IAR
		if timerUp && !active {
			active = true
			return 27
		}
		return 1023
	}
	if a>>16 == 0x0800 { // the distributor
		return 0
	}
	stop("a load from %#x, where nothing is", a)
	return 0
}

func write(a, v uint64) {
	switch {
	case a == 0x09000000:
		if sent++; sent > most {
			stop("the guest sent more than %d bytes", most)
		}
		if _, e := console.Write([]byte{byte(v)}); e != nil {
			stop("the console: %v", e)
		}
	case a == 0x08010010: // GICC_EOIR
		if v&1023 == 27 {
			timerUp, active = false, false
			must("hv_vcpu_set_vtimer_mask", uintptr(vcpu), 0)
		}
	case a>>16 == 0x0800, a>>12 == 0x08010, a>>12 == 0x09000:
	default:
		stop("a store of %#x to %#x, where nothing is", v, a)
	}
}

// abort is a load or a store at an address without memory: the syndrome says which register and how wide.
func abort(s, a uint64) {
	if s>>24&1 == 0 {
		stop("an access to %#x whose instruction the processor doesn't describe", a)
	}
	size, n := uint(8)<<(s>>22&3), s>>16&31
	if s>>6&1 == 1 {
		note("a store to a device")
		v := x(n)
		if size < 64 {
			v &= 1<<size - 1
		}
		write(a, v)
	} else {
		note("a load from a device")
		v := read(a)
		if size < 64 {
			v &= 1<<size - 1
			if s>>21&1 == 1 { // signed
				v = uint64(int64(v<<(64-size)) >> (64 - size))
			}
		}
		if s>>15&1 == 0 {
			v = uint64(uint32(v))
		}
		setX(n, v)
	}
	set(regPC, get(regPC)+4)
}

// system is mrs or msr of a register that the framework leaves to us.
func system(s uint64) {
	dir := "written"
	if s&1 == 1 {
		dir = "read as 0"
	}
	note("the system register s%d_%d_c%d_c%d_%d, %s", s>>20&3, s>>14&7, s>>10&15, s>>1&15, s>>17&7, dir)
	if s&1 == 1 {
		setX(s>>5&31, 0)
	}
	set(regPC, get(regPC)+4)
}

// exception handles one, and says whether the guest goes on.
func exception(s uint64) bool {
	switch ec := s >> 26 & 63; ec {
	case 0x24:
		abort(s, exitAt.pa)
	case 0x16: // hvc: the pc is behind it already
		f := x(0)
		note("hvc %#x", f)
		switch f {
		case 0x84000000:
			setX(0, 0x10001)
		case 0x84000008, 0x84000009:
			return false
		default:
			setX(0, ^uint64(0))
		}
	case 0x01:
		note("wfi or wfe")
		set(regPC, get(regPC)+4)
		time.Sleep(100 * time.Microsecond)
	case 0x18:
		system(s)
	default:
		stop("an exception of class %#x that the monitor doesn't know", ec)
	}
	return true
}

// ask prints what this macOS says of itself, before there is a machine.
func ask() {
	for _, n := range []string{"hv_vcpu_set_pending_interrupt", "hv_vcpu_set_vtimer_mask", "hv_vcpu_config_get_feature_reg", "hv_vm_config_get_max_ipa_size",
		"hv_vm_config_get_el2_supported", "hv_gic_create", "hv_gic_set_spi"} {
		say("the framework has %s: %v", n, api.has(n))
	}
	if e := try("hv_vm_config_get_max_ipa_size", p(&small)); e != nil {
		say("the largest guest address: %v", e)
	} else {
		say("the largest guest address: %d bits", small)
	}
	if e := try("hv_vm_config_get_el2_supported", p(&flag)); e != nil {
		say("a machine inside the machine: %v", e)
	} else {
		say("a machine inside the machine: %d", flag)
	}
}

// watch ends a run after `limit`: it asks the processor to come back, and ends the program when it doesn't.
func watch(done chan struct{}) {
	select {
	case <-done:
		return
	case <-time.After(limit):
	}
	timedOut.Store(true)
	e := try("hv_vcpus_exit", p(&vcpu), 1)
	select {
	case <-done:
	case <-time.After(grace):
		say("STOPPED: %v are over, and the processor didn't come back; hv_vcpus_exit said: %v", limit, e)
		quit(3)
	}
}

func guest(path string) {
	ask()
	step("hv_vm_create", 0)
	entry := load(path)
	step("hv_vcpu_create", p(&vcpu), p(&exitAt), 0)
	if exitAt == nil {
		stop("hv_vcpu_create gave no place for the exits")
	}
	made = true
	set(regPC, entry)
	set(regCPSR, 0x3c5)                                              // EL1 with its own stack pointer, every interrupt masked
	step("hv_vcpu_set_sys_reg", uintptr(vcpu), sctlrEL1, 0x30d00800) // translation and caches off
	step("hv_vcpu_set_sys_reg", uintptr(vcpu), mpidrEL1, 0x80000000)
	step("hv_vcpu_set_vtimer_mask", uintptr(vcpu), 0)
	say("what the framework says of the processor before the first run:")
	registers(idRegs)
	done := make(chan struct{})
	defer close(done)
	go watch(done)
	start := time.Now()
	for {
		if timedOut.Load() {
			stop("%v are over", limit)
		}
		up := uintptr(0)
		if timerUp && !active {
			up = 1
		}
		// 0 is HV_INTERRUPT_TYPE_IRQ. Said before every run, both ways: whether a run's end takes it back isn't known.
		must("hv_vcpu_set_pending_interrupt", uintptr(vcpu), 0, up)
		must("hv_vcpu_run", uintptr(vcpu))
		switch exitAt.reason {
		case 0:
			note("cancelled")
		case 1:
			if !exception(exitAt.syndrome) {
				say("the guest switched the machine off after %v", time.Since(start).Round(time.Microsecond))
				table()
				return
			}
		case 2:
			note("the timer rang")
			timerUp = true
		default:
			stop("an exit whose reason the monitor doesn't know")
		}
	}
}

func signCheck() {
	step("hv_vm_create", 0)
	say("the framework takes the program's signature")
	step("hv_vm_destroy")
}

// run is the program: 0 the guest switched off, 1 stopped with a reason, 2 a wrong call of the program. (3 is watch's.)
func run(args []string) (status int) {
	vcpu, exitAt, memory, made, seen, sent, timerUp, active = 0, nil, nil, false, map[string]*kind{}, 0, false, false
	timedOut.Store(false)
	if len(args) != 1 {
		say("usage: first GUEST | first sign-check")
		return 2
	}
	if api == nil {
		say("STOPPED: this program is for macOS on arm64")
		return 1
	}
	runtime.LockOSThread() // a processor belongs to the thread that made it
	defer func() {
		why := recover()
		if why == nil {
			return
		}
		s, ours := why.(stopped)
		if !ours {
			panic(why)
		}
		status = 1
		say("STOPPED: %s", string(s))
		if made {
			say("the last exit: reason %d, syndrome %#x, va %#x, pa %#x", exitAt.reason, exitAt.syndrome, exitAt.va, exitAt.pa)
			state()
			table()
		}
	}()
	if e := api.open(); e != "" {
		stop("%s", e)
	}
	say("the framework is loaded")
	if args[0] == "sign-check" {
		signCheck()
	} else {
		guest(args[0])
	}
	return 0
}

func main() { os.Exit(run(os.Args[1:])) }
