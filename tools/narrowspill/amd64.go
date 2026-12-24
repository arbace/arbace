package main

import (
	"fmt"

	"narrowspill/x86asm" // Go's own decoder, the pinned toolchain's (bin/narrowspill's overlay)
)

// amd64's instructions are Go's decoder's, reduced to what the scan asks
type amd64 struct {
	pcs []uint64
	in  []x86asm.Inst
	end uint64
}

// decodeAmd64 decodes the function's bytes; bad counts the bytes the decoder refused, each stepped over
func decodeAmd64(b []byte, pc uint64) (code, int) {
	c := &amd64{end: pc + uint64(len(b))}
	bad := 0
	for o := 0; o < len(b); {
		in, err := x86asm.Decode(b[o:], 64)
		if err != nil || in.Len == 0 {
			in, bad = x86asm.Inst{Len: 1}, bad+1
		}
		c.pcs = append(c.pcs, pc+uint64(o))
		c.in = append(c.in, in)
		o += in.Len
	}
	return c, bad
}

func (c *amd64) len() int        { return len(c.in) }
func (c *amd64) pc(i int) uint64 { return c.pcs[i] }
func (c *amd64) args() []int     { return []int{0, 3, 1, 7, 6, 8, 9, 10, 11} }

func (c *amd64) flow(i int) flow {
	in := &c.in[i]
	target := func() uint64 {
		if r, ok := in.Args[0].(x86asm.Rel); ok {
			return c.pcs[i] + uint64(in.Len) + uint64(int64(r))
		}
		return 0
	}
	switch in.Op {
	case 0, x86asm.INT, x86asm.UD2, x86asm.UD1, x86asm.HLT:
		return flow{}
	case x86asm.RET, x86asm.LRET:
		return flow{ret: true}
	case x86asm.CALL:
		t := target()
		return flow{next: true, isCall: true, call: t, indirect: t == 0}
	case x86asm.JMP:
		t := target()
		return flow{jump: t, indirect: t == 0}
	case x86asm.JA, x86asm.JAE, x86asm.JB, x86asm.JBE, x86asm.JCXZ, x86asm.JE, x86asm.JECXZ, x86asm.JG, x86asm.JGE,
		x86asm.JL, x86asm.JLE, x86asm.JNE, x86asm.JNO, x86asm.JNP, x86asm.JNS, x86asm.JO, x86asm.JP, x86asm.JRCXZ, x86asm.JS:
		return flow{next: true, jump: target()}
	}
	return flow{next: true}
}

// gpr is a general register's number and width in bits, high its second byte (AH)
func gpr(a x86asm.Arg) (r, bits int, high, ok bool) {
	g, ok := a.(x86asm.Reg)
	if !ok {
		return
	}
	switch {
	case g >= x86asm.AL && g <= x86asm.BL:
		return int(g - x86asm.AL), 8, false, true
	case g >= x86asm.AH && g <= x86asm.BH:
		return int(g - x86asm.AH), 8, true, true
	case g >= x86asm.SPB && g <= x86asm.R15B:
		return int(g-x86asm.SPB) + 4, 8, false, true
	case g >= x86asm.AX && g <= x86asm.R15W:
		return int(g - x86asm.AX), 16, false, true
	case g >= x86asm.EAX && g <= x86asm.R15L:
		return int(g - x86asm.EAX), 32, false, true
	case g >= x86asm.RAX && g <= x86asm.R15:
		return int(g - x86asm.RAX), 64, false, true
	}
	return 0, 0, false, false
}

func spslot(a x86asm.Arg, size int) (slot, bool) {
	m, ok := a.(x86asm.Mem)
	if !ok || m.Base != x86asm.RSP || m.Index != 0 || m.Segment != 0 {
		return slot{}, false
	}
	return slot{m.Disp, size}, true
}

func (c *amd64) reload(i int) (int, slot, bool, bool) {
	in := &c.in[i]
	if in.Op != x86asm.MOV && in.Op != x86asm.MOVZX {
		return 0, slot{}, false, false
	}
	r, bits, _, ok := gpr(in.Args[0])
	s, sp := spslot(in.Args[1], in.MemBytes)
	if !ok || !sp || bits != 32 || in.MemBytes == 0 || in.MemBytes > 4 {
		return 0, slot{}, false, false
	}
	return r, s, false, true
}

func (c *amd64) store(i int) (int, slot, bool) {
	in := &c.in[i]
	if in.Op != x86asm.MOV {
		return 0, slot{}, false
	}
	r, _, high, ok := gpr(in.Args[1])
	s, sp := spslot(in.Args[0], in.MemBytes)
	return r, s, ok && sp && !high
}

func reads(op x86asm.Op) bool { // an instruction whose first operand is only read
	switch op {
	case x86asm.CMP, x86asm.TEST, x86asm.BT, x86asm.PUSH, x86asm.NOP, x86asm.UCOMISD, x86asm.UCOMISS, x86asm.COMISD,
		x86asm.COMISS, x86asm.PTEST, x86asm.DIV, x86asm.IDIV, x86asm.MUL, x86asm.PREFETCHNTA, x86asm.PREFETCHT0:
		return true
	}
	return false
}

func (c *amd64) writes(i int) (slot, bool) {
	in := &c.in[i]
	if reads(in.Op) {
		return slot{}, false
	}
	n := in.MemBytes
	if n == 0 {
		n = 8
	}
	return spslot(in.Args[0], n)
}

func (c *amd64) address(i int) (int64, bool) {
	in := &c.in[i]
	if in.Op != x86asm.LEA {
		return 0, false
	}
	s, ok := spslot(in.Args[1], 0)
	return s.off, ok
}

func (c *amd64) move(i int) (int, bool) {
	in := &c.in[i]
	switch in.Op {
	case x86asm.MOV, x86asm.MOVZX, x86asm.MOVUPS, x86asm.MOVSS, x86asm.MOVSD_XMM, x86asm.MOVQ, x86asm.MOVD:
	case x86asm.XOR: // the zero constant
		if in.Args[0] != in.Args[1] {
			return 0, false
		}
	default:
		return 0, false
	}
	for _, a := range in.Args[:2] {
		if m, ok := a.(x86asm.Mem); ok && (m.Base != x86asm.RSP || m.Index != 0) {
			return 0, false
		}
	}
	if r, _, _, ok := gpr(in.Args[0]); ok {
		return r, true
	}
	return -1, true
}

func (c *amd64) step(i int, t *taint, width int, sext bool) string {
	in := &c.in[i]
	if in.Op == x86asm.NOP { // its operand is padding
		return ""
	}
	var bits int // the operation's width: its first operand's
	for _, a := range in.Args {
		if m, ok := a.(x86asm.Mem); ok {
			for _, r := range []x86asm.Reg{m.Base, m.Index} {
				if r >= x86asm.RAX && r <= x86asm.R15 && r != x86asm.RSP && t.bits[r-x86asm.RAX] != 0 {
					if in.Op == x86asm.LEA {
						continue // arithmetic
					}
					return "address"
				}
			}
		}
	}
	dst, dbits, dhigh, isreg := gpr(in.Args[0])
	bits = dbits
	if !isreg {
		bits = 8 * in.MemBytes
	}
	if bits == 0 || bits > 64 {
		bits = 64
	}
	lim := ones(bits)
	get := func(a x86asm.Arg) uint64 {
		r, n, high, ok := gpr(a)
		if !ok {
			return 0
		}
		if high {
			return t.bits[r] >> 8 & 0xFF
		}
		return t.bits[r] & ones(n)
	}
	put := func(m uint64, pure bool) {
		if !isreg {
			return
		}
		old := uint64(0)
		if dbits < 32 { // the rest of the register stays
			old = t.bits[dst] &^ lim
			if dhigh {
				old, m = t.bits[dst]&^0xFF00, m<<8
			}
		}
		t.set(dst, m&lim|old, pure)
	}
	pure := func(a x86asm.Arg) bool { r, _, _, ok := gpr(a); return ok && t.pure>>r&1 == 1 }
	src := in.Args[1]
	all := get(in.Args[0]) | get(src)
	imm, isimm := src.(x86asm.Imm)
	carry := func(kind string) string {
		if all != 0 {
			return fmt.Sprintf("%d-bit %s", bits, kind)
		}
		return ""
	}
	switch in.Op {
	case x86asm.MOV:
		m := get(src)
		if !isreg {
			if m != 0 {
				return fmt.Sprintf("%d-bit store", bits)
			}
			return ""
		}
		put(m, pure(src))
	case x86asm.MOVZX, x86asm.MOVSX, x86asm.MOVSXD:
		m := get(src)
		if _, n, _, ok := gpr(src); ok && in.Op != x86asm.MOVZX && m>>(n-1)&1 == 1 {
			m |= ^uint64(0) << (n - 1)
		}
		put(m, in.Op == x86asm.MOVZX && pure(src))
	case x86asm.LEA:
		m := in.Args[1].(x86asm.Mem)
		var x uint64
		for _, r := range []x86asm.Reg{m.Base, m.Index} {
			if r >= x86asm.RAX && r <= x86asm.R15 && r != x86asm.RSP {
				x |= t.bits[r-x86asm.RAX]
			}
		}
		if x &= lim; bits == 64 && x != 0 {
			return "64-bit arithmetic"
		}
		put(up(x), false)
	case x86asm.XOR, x86asm.OR, x86asm.AND, x86asm.ADD, x86asm.SUB, x86asm.IMUL, x86asm.ADC, x86asm.SBB:
		if in.Op == x86asm.IMUL && src == nil {
			if s := carry("multiplication"); s != "" || t.bits[0]&lim != 0 {
				return fmt.Sprintf("%d-bit multiplication", bits)
			}
			t.set(0, 0, false)
			t.set(2, 0, false)
			return ""
		}
		if !isreg { // to memory: the sum's bits below the width
			return carry("store")
		}
		if (in.Op == x86asm.XOR || in.Op == x86asm.SUB || in.Op == x86asm.SBB) && in.Args[0] == src {
			put(0, false)
			break
		}
		m := all
		switch in.Op {
		case x86asm.AND:
			if isimm {
				m &= uint64(imm)
			}
		case x86asm.OR:
			if isimm {
				m &^= uint64(imm)
			}
		case x86asm.IMUL:
			if in.Args[2] != nil {
				m = get(src)
			}
			m = up(m)
		case x86asm.XOR:
		default:
			m = up(m)
		}
		if bits == 64 && m != 0 {
			return "64-bit arithmetic"
		}
		put(m, false)
	case x86asm.NEG, x86asm.INC, x86asm.DEC, x86asm.NOT:
		if !isreg {
			return ""
		}
		m := get(in.Args[0])
		if in.Op != x86asm.NOT {
			m = up(m)
		}
		put(m, false)
	case x86asm.SHL, x86asm.SHR, x86asm.SAR, x86asm.ROL, x86asm.ROR, x86asm.RCL, x86asm.RCR:
		m := get(in.Args[0])
		if !isimm {
			if get(src)&63 != 0 {
				return "shift count"
			}
			if in.Op == x86asm.SHL {
				m = up(m)
			} else if m != 0 {
				m = lim
			}
		} else {
			n := int(imm) & (bits - 1)
			neg := in.Op == x86asm.SAR && m>>(bits-1)&1 == 1
			switch in.Op {
			case x86asm.SHL:
				m <<= n
			case x86asm.SHR, x86asm.SAR:
				m >>= n
				if neg {
					m |= lim &^ (lim >> n)
				}
			case x86asm.ROL:
				m = m<<n | m>>(bits-n)
			case x86asm.ROR:
				m = m>>n | m<<(bits-n)
			default:
				if m != 0 {
					m = lim
				}
			}
		}
		if !isreg {
			return ""
		}
		put(m, false)
	case x86asm.CMP:
		if all == 0 {
			return ""
		}
		if sext && isimm && pure(in.Args[0]) && int64(imm) >= 0 && uint64(imm) < 1<<(width-1) && !c.signedUse(i) {
			return ""
		}
		return carry("compare")
	case x86asm.TEST:
		m := all
		if isimm {
			m &= uint64(imm)
		} else if in.Args[0] != src { // a bit both hold, or one of them
			m = all
		}
		if m != 0 && !(sext && in.Args[0] == src && pure(src) && !c.signedUse(i)) {
			return fmt.Sprintf("%d-bit test", bits)
		}
	case x86asm.BT:
		if isimm {
			if get(in.Args[0])>>(uint(imm)&63)&1 == 1 {
				return "bit test"
			}
		} else if get(in.Args[0]) != 0 || get(src)&63 != 0 {
			return "bit test"
		}
	case x86asm.BTS, x86asm.BTR, x86asm.BTC:
		if get(src)&63 != 0 {
			return "bit index"
		}
		put(get(in.Args[0]), false)
	case x86asm.DIV, x86asm.IDIV, x86asm.MUL:
		if get(in.Args[0])|t.bits[0]&lim != 0 || in.Op != x86asm.MUL && t.bits[2]&lim != 0 {
			return fmt.Sprintf("%d-bit division or multiplication", bits)
		}
		t.set(0, 0, false)
		t.set(2, 0, false)
	case x86asm.CDQ, x86asm.CQO, x86asm.CWD:
		n := map[x86asm.Op]int{x86asm.CWD: 15, x86asm.CDQ: 31, x86asm.CQO: 63}[in.Op]
		if t.bits[0]>>n&1 == 1 {
			return "sign extension"
		}
		t.set(2, 0, false)
	case x86asm.BSF, x86asm.BSR, x86asm.LZCNT, x86asm.TZCNT, x86asm.POPCNT:
		if get(src) != 0 {
			return fmt.Sprintf("%d-bit count", bits)
		}
		put(0, false)
	case x86asm.BSWAP:
		m := get(in.Args[0])
		if m != 0 {
			m = lim
		}
		put(m, false)
	case x86asm.CMOVA, x86asm.CMOVAE, x86asm.CMOVB, x86asm.CMOVBE, x86asm.CMOVE, x86asm.CMOVG, x86asm.CMOVGE,
		x86asm.CMOVL, x86asm.CMOVLE, x86asm.CMOVNE, x86asm.CMOVNO, x86asm.CMOVNP, x86asm.CMOVNS, x86asm.CMOVO,
		x86asm.CMOVP, x86asm.CMOVS:
		put(all, false)
	case x86asm.PUSH:
		return ""
	case x86asm.XCHG, x86asm.XADD, x86asm.CMPXCHG:
		if all != 0 || in.Op == x86asm.CMPXCHG && t.bits[0]&lim != 0 {
			return fmt.Sprintf("%d-bit exchange", bits)
		}
		if r, _, _, ok := gpr(src); ok && in.Op != x86asm.CMPXCHG {
			t.set(r, 0, false)
		}
		if in.Op == x86asm.CMPXCHG {
			t.set(0, 0, false)
		}
	default: // conversions, moves to vector registers, the vector instructions: a general register read is a demand
		var m uint64
		for _, a := range in.Args[1:] {
			m |= get(a)
		}
		if m != 0 {
			return in.Op.String()
		}
		if isreg && !reads(in.Op) {
			put(0, false)
		}
	}
	return ""
}

// signedUse says whether the flags instruction i sets are read by a signed condition, or may be: only the
// instructions right after it are looked at, where gc puts the use
func (c *amd64) signedUse(i int) bool {
	for j := i + 1; j < c.len() && j < i+8; j++ {
		switch op := c.in[j].Op; op {
		case x86asm.JG, x86asm.JGE, x86asm.JL, x86asm.JLE, x86asm.JS, x86asm.JNS, x86asm.JO, x86asm.JNO, x86asm.SETG,
			x86asm.SETGE, x86asm.SETL, x86asm.SETLE, x86asm.SETS, x86asm.SETNS, x86asm.CMOVG, x86asm.CMOVGE, x86asm.CMOVL,
			x86asm.CMOVLE, x86asm.CMOVS, x86asm.CMOVNS:
			return true
		case x86asm.JMP, x86asm.RET, x86asm.CALL, x86asm.CMP, x86asm.TEST:
			return false
		}
	}
	return false
}

// loadBits is the width of the load from memory in is, 0 when it is none
func loadBits(in *x86asm.Inst) int {
	if _, ok := in.Args[1].(x86asm.Mem); ok {
		return 8 * in.MemBytes
	}
	return 0
}

func (c *amd64) def(i, reg int) (state, []int, bool) {
	in := &c.in[i]
	switch in.Op {
	case x86asm.DIV, x86asm.IDIV, x86asm.MUL, x86asm.CDQ, x86asm.CQO, x86asm.CPUID, x86asm.RDTSC, x86asm.CMPXCHG:
		if reg == 0 || reg == 2 || in.Op == x86asm.CPUID && (reg == 1 || reg == 3) {
			_, bits, _, ok := gpr(in.Args[0])
			if ok && bits == 32 || in.Op == x86asm.CDQ || in.Op == x86asm.CPUID || in.Op == x86asm.RDTSC {
				if in.Op == x86asm.CDQ && reg == 0 {
					return wide, nil, false
				}
				return state{zx: 32, sx: 65}, nil, true
			}
			return wide, nil, true
		}
		return wide, nil, false
	case x86asm.XCHG, x86asm.XADD:
		if r, bits, _, ok := gpr(in.Args[1]); ok && r == reg {
			if bits == 32 {
				return state{zx: 32, sx: 65}, nil, true
			}
			return wide, nil, true
		}
	}
	r, bits, _, ok := gpr(in.Args[0])
	if !ok || r != reg || reads(in.Op) {
		return wide, nil, false
	}
	switch in.Op {
	case x86asm.IMUL:
		if in.Args[1] == nil {
			return wide, nil, true
		}
	case x86asm.MOVZX:
		n := 8 * in.MemBytes
		if _, b, _, ok := gpr(in.Args[1]); ok {
			n = b
		}
		return state{zx: n, sx: n + 1, load: loadBits(in)}, nil, true
	case x86asm.MOVSX, x86asm.MOVSXD:
		n := 8 * in.MemBytes
		if _, b, _, ok := gpr(in.Args[1]); ok {
			n = b
		}
		if bits == 64 {
			return state{zx: 65, sx: n}, nil, true
		}
		return state{zx: 32, sx: 65}, nil, true
	case x86asm.MOV:
		if s, sb, _, ok := gpr(in.Args[1]); ok && bits >= 32 && sb == bits {
			if bits == 64 {
				return wide, []int{s}, true
			}
			return state{zx: 32, sx: 65}, nil, true
		}
		if n := loadBits(in); n >= 32 {
			if n == 32 {
				return state{zx: 32, sx: 65, load: n}, nil, true
			}
			return state{zx: 65, sx: 65, load: n}, nil, true
		}
		if k, ok := in.Args[1].(x86asm.Imm); ok && bits >= 32 {
			v, n := uint64(k), 0
			if bits == 32 {
				v &= ones(32)
			}
			for n < 64 && v>>n != 0 {
				n++
			}
			if n == 64 {
				n = 65
			}
			return state{zx: n, sx: 65}, nil, true
		}
	case x86asm.XOR:
		if in.Args[0] == in.Args[1] && bits >= 32 {
			return state{zx: 0, sx: 1}, nil, true
		}
	case x86asm.AND:
		if k, ok := in.Args[1].(x86asm.Imm); ok && bits >= 32 && k >= 0 {
			n := 0
			for uint64(k)>>n != 0 {
				n++
			}
			return state{zx: n, sx: n + 1}, nil, true
		}
	case x86asm.BSF, x86asm.BSR, x86asm.LZCNT, x86asm.TZCNT, x86asm.POPCNT:
		return state{zx: 7, sx: 8}, nil, true
	}
	if bits < 32 { // the rest of the register is as it was
		return wide, nil, true
	}
	if bits == 32 {
		return state{zx: 32, sx: 65}, nil, true
	}
	if in.Op == x86asm.CMOVE || in.Op == x86asm.CMOVNE {
		if s, _, _, ok := gpr(in.Args[1]); ok {
			return wide, []int{reg, s}, true
		}
	}
	return wide, nil, true
}
