//go:build a64i

package main

import (
	"bytes"
	"encoding/binary"
	"os"
	"sync/atomic"
	"testing"
	"time"

	"arbace/a64i"
	"arbace/a64m"
)

// soft is the framework over Arbace's software processor (go/arbace/a64i): the guests run under the same monitor as on the Mac. What leaves the
// guest, and with which syndrome, is decided here, from the instruction's word: a load or a store without memory, wfi, hvc, and the
// system registers in `leaves`. Its caches are always right, so it can't tell of a missing flush.
type soft struct {
	t       *testing.T
	cpu     *a64i.CPU
	id      map[uint32]uint64
	mem     []byte
	exit    exitInfo
	line    bool // the virtual timer's
	masked  bool
	pending bool
	keeps   bool // a pending interrupt outlives a run (which of the two the framework does isn't known here)
	kicked  atomic.Bool
}

// leaves are the system registers that are the monitor's: OSDLR_EL1, OSLAR_EL1, OSLSR_EL1, and one more to read.
var leaves = map[uint32]bool{0x809c: true, 0x8084: true, 0x808c: true, 0xc024: true}

func (s *soft) Page(pa uint64) []byte {
	if o := pa - ramAt; o < uint64(len(s.mem)) {
		return s.mem[o : o+4096 : o+4096]
	}
	return nil
}
func (s *soft) Device(pa uint64) bool { return false }
func (s *soft) Load(pa uint64, size int) uint64 {
	s.t.Errorf("a load from %#x went past the monitor", pa)
	return 0
}
func (s *soft) Store(pa uint64, size int, v uint64) {
	s.t.Errorf("a store to %#x went past the monitor", pa)
}
func (s *soft) IRQ() bool        { return s.pending }
func (s *soft) Call(c *a64i.CPU) { s.t.Error("hvc went past the monitor") }
func (s *soft) Line(irq int, level bool) {
	if irq == 27 {
		s.line = level
	}
}

func (s *soft) open() string      { return "" }
func (s *soft) has(n string) bool { return n != "hv_gic_create" }
func (s *soft) reg(n uintptr) *uint64 {
	if n == regPC {
		return &s.cpu.PC
	}
	return &s.cpu.X[n]
}

func (s *soft) call(n string, a ...uintptr) uint64 {
	switch n {
	case "hv_vm_config_get_max_ipa_size":
		*at[uint32](a[0]) = 42
	case "hv_vm_config_get_el2_supported", "hv_vm_create", "sys_dcache_flush", "sys_icache_invalidate":
	case "hv_vm_map":
		s.mem = (*at[[ramSize]byte](a[0]))[:]
		if a[1] != ramAt || a[2] != ramSize {
			s.t.Error("another memory")
		}
	case "hv_vcpu_create":
		s.cpu = a64i.NewSys(s, s.id)
		s.masked = true
		*at[uint64](a[0]), *at[*exitInfo](a[1]) = 0, &s.exit // the first processor's number is 0
	case "hv_vcpu_get_reg":
		*at[uint64](a[2]) = *s.reg(a[1])
	case "hv_vcpu_set_reg":
		if a[1] == regCPSR {
			if a[2] != 0x3c5 {
				s.t.Errorf("cpsr %#x", a[2])
			}
			break
		}
		*s.reg(a[1]) = uint64(a[2])
	case "hv_vcpu_set_sys_reg":
		if a[1] == sctlrEL1 {
			s.cpu.Sys.SCTLR = uint64(a[2])
		} else {
			s.id[uint32(a[1])] = uint64(a[2])
		}
	case "hv_vcpu_get_sys_reg":
		*at[uint64](a[2]) = s.id[uint32(a[1])]
	case "hv_vcpu_set_vtimer_mask":
		s.masked = a[1] != 0
	case "hv_vcpu_set_pending_interrupt":
		s.pending = a[2] != 0
	case "hv_vcpus_exit":
		s.kicked.Store(true)
	case "hv_vcpu_run":
		s.cpu.Sys.Attend()
		s.exit = s.run()
		if !s.keeps {
			s.pending = false
		}
	default:
		s.t.Errorf("the monitor calls %s", n)
	}
	return 0
}

// run goes on to the next exit.
func (s *soft) run() exitInfo {
	c := s.cpu
	for {
		if s.kicked.Load() {
			return exitInfo{}
		}
		if s.line && !s.masked {
			s.masked = true
			return exitInfo{reason: 2}
		}
		if c.PC-ramAt < ramSize {
			w := uint64(binary.LittleEndian.Uint32(s.mem[c.PC-ramAt:]))
			switch {
			case w&0xffe0001f == 0xd4000002: // hvc
				c.PC += 4
				return exc(0x16, w>>5&0xffff)
			case w == 0xd503207f: // wfi: the time goes on
				c.Sys.Skip += 4000
				return exc(0x01, 0x1f<<20)
			case w&0xffd00000 == 0xd5100000: // msr, mrs
				if r := w>>5&0x7fff | 0x8000; leaves[uint32(r)] {
					return exc(0x18, r>>14&3<<20|r&7<<17|r>>11&7<<14|r>>7&15<<10|w&31<<5|r>>3&15<<1|w>>21&1)
				}
			case w&0x3f000000 == 0x39000000: // a load or a store with an offset
				size, opc := w>>30, w>>22&3
				va := c.X[w>>5&31] + w>>10&0xfff<<size
				if va-ramAt >= ramSize {
					iss := uint64(valid) | size<<22 | w&31<<16
					if opc == 0 {
						iss |= isw
					}
					if opc >= 2 {
						iss |= sse
					}
					if opc == 2 || size == 3 {
						iss |= sf
					}
					e := dabt(iss, va)
					e.va = va
					return e
				}
			}
		}
		if c.SysStep() != a64i.StepOK {
			s.t.Errorf("the processor stopped: %s", c.Sys.Why)
			return exitInfo{reason: 3}
		}
	}
}

func boot(t *testing.T, guest string, keeps bool) (string, string, *soft) {
	b, err := os.ReadFile(os.Getenv("MACFIRST_IDREGS"))
	if err != nil {
		t.Fatal(err)
	}
	id, err := a64m.ReadID(string(b))
	if err != nil {
		t.Fatal(err)
	}
	s := &soft{t: t, id: id, keeps: keeps}
	var o, e bytes.Buffer
	api, console, report, limit, grace = s, &o, &e, 10*time.Second, time.Second
	if st := run([]string{os.Getenv("MACFIRST_GUESTS") + "/" + guest}); st != 0 {
		t.Errorf("status %d\n%s", st, e.String())
	}
	if d := os.Getenv("MACFIRST_KEEP"); d != "" { // for shell-test.sh
		if os.WriteFile(d+"/"+guest+".out", o.Bytes(), 0o644) != nil || os.WriteFile(d+"/"+guest+".err", e.Bytes(), 0o644) != nil {
			t.Error("MACFIRST_KEEP")
		}
	}
	return o.String(), e.String(), s
}

func TestGuests(t *testing.T) {
	for _, g := range []string{"hello", "idregs"} {
		want, err := os.ReadFile(os.Getenv("MACFIRST_GUESTS") + "/" + g + ".want")
		if err != nil || len(want) == 0 {
			t.Fatal("nothing to compare with", err)
		}
		for _, keeps := range []bool{false, true} {
			out, rep, s := boot(t, g, keeps)
			if out != string(want) {
				t.Errorf("%s (keeps %v):\n%s\nnot\n%s", g, keeps, out, want)
			}
			t.Logf("%s: %d bytes compared, %d instructions, %d interrupts\n%s", g, len(want), s.cpu.Steps, s.cpu.Sys.Interrupts, rep)
		}
	}
}
