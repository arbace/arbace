package main

import (
	"encoding/binary"
	"fmt"
)

// arm64's instructions are read by their fields (the Arm architecture's encoding groups), the ones gc writes
type arm64 struct {
	b    []byte
	base uint64
}

func decodeArm64(b []byte, pc uint64) code { return arm64{b, pc} }

func (c arm64) len() int        { return len(c.b) / 4 }
func (c arm64) pc(i int) uint64 { return c.base + uint64(4*i) }
func (c arm64) w(i int) uint32  { return binary.LittleEndian.Uint32(c.b[4*i:]) }

func (c arm64) args() []int { return []int{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15} }

func (c arm64) flow(i int) flow {
	w, pc := c.w(i), c.pc(i)
	rel := func(v uint32, bits int) uint64 { return pc + uint64(int64(int32(v<<(32-bits))>>(32-bits))*4) }
	switch {
	case w>>26 == 0x05:
		return flow{jump: rel(w, 26)}
	case w>>26 == 0x25:
		return flow{next: true, isCall: true, call: rel(w, 26)}
	case w>>24 == 0x54, w>>25&0x3F == 0x1A: // B.cond, CBZ, CBNZ
		return flow{next: true, jump: rel(w>>5, 19)}
	case w>>25&0x3F == 0x1B: // TBZ, TBNZ
		return flow{next: true, jump: rel(w>>5, 14)}
	case w>>25 == 0x6B: // to a register
		switch w >> 21 & 0xF {
		case 0:
			return flow{indirect: true}
		case 1:
			return flow{next: true, isCall: true, indirect: true}
		}
		return flow{ret: true}
	case w == 0, w>>21 == 0x6A1: // padding, BRK
		return flow{}
	}
	return flow{next: true}
}

// a mem is a load or a store: its base, index and offset, the registers moved and their size
type mem struct {
	load, signed, fp bool
	rt, rt2          int // -1 for none
	size             int
	base, index      int // index -1 for none
	windex           bool
	off              int64
	plain            bool // base and offset alone, no writeback
	atomic           bool
}

func arm64mem(w uint32) (m mem, ok bool) {
	if w>>25&5 != 4 {
		return m, false
	}
	m = mem{rt: int(w & 31), rt2: -1, base: int(w >> 5 & 31), index: -1, fp: w>>26&1 == 1}
	switch w >> 27 & 7 {
	case 7: // one register
		size, opc := w>>30, w>>22&3
		m.size = 1 << size
		m.load, m.signed = opc != 0, opc >= 2
		if m.fp {
			m.load, m.signed = opc&1 == 1, false
			if opc >= 2 {
				m.size = 16
			}
		}
		switch {
		case w>>24&1 == 1:
			m.off, m.plain = int64(w>>10&0xFFF)*int64(m.size), true
		case w>>21&1 == 0:
			m.off, m.plain = int64(int32(w<<11)>>23), w>>10&3 == 0
		case w>>10&3 == 2:
			m.index, m.windex = int(w>>16&31), w>>13&1 == 0
		default: // an atomic: rs read, rt loaded
			m.load, m.signed, m.atomic, m.rt2 = true, false, true, int(w>>16&31)
		}
		return m, true
	case 5: // a pair
		opc := w >> 30
		m.rt2, m.load = int(w>>10&31), w>>22&1 == 1
		m.size = 8
		if m.fp {
			m.size = 4 << opc
		} else if opc != 2 {
			m.size, m.signed = 4, opc == 1
		}
		m.off, m.plain = int64(int32(w<<10)>>25)*int64(m.size), w>>23&1 == 0
		return m, true
	case 3: // a literal
		m.base, m.load, m.size = -1, true, 4
		if w>>30 == 1 {
			m.size = 8
		}
		m.signed = w>>30 == 2
		return m, true
	case 1: // exclusive and ordered; SIMD structures
		m.size = 1 << (w >> 30)
		if !m.fp {
			m.load = w>>22&1 == 1
			if w>>23&1 == 0 || w>>21&1 == 1 { // exclusive (its status register is written) or compare and swap
				m.atomic, m.rt2 = true, int(w>>16&31)
			}
		}
		return m, true
	}
	return m, false
}

func (m mem) sp() bool { return m.base == 31 && m.plain && m.index < 0 }

func (c arm64) reload(i int) (int, slot, bool, bool) {
	m, ok := arm64mem(c.w(i))
	if !ok || !m.load || m.fp || !m.sp() || m.size == 8 || m.rt2 >= 0 || m.rt == 31 {
		return 0, slot{}, false, false
	}
	return m.rt, slot{m.off, m.size}, m.signed, true
}

func (c arm64) store(i int) (int, slot, bool) {
	m, ok := arm64mem(c.w(i))
	if !ok || m.load || m.fp || !m.sp() || m.rt2 >= 0 || m.rt == 31 {
		return 0, slot{}, false
	}
	return m.rt, slot{m.off, m.size}, true
}

func (c arm64) writes(i int) (slot, bool) {
	m, ok := arm64mem(c.w(i))
	if !ok || m.load || !m.sp() {
		return slot{}, false
	}
	n := m.size
	if m.rt2 >= 0 {
		n *= 2
	}
	return slot{m.off, n}, true
}

// address: ADD of the stack pointer and a constant. R27 is the assembler's own, for an offset too far for the instruction
func (c arm64) address(i int) (int64, bool) {
	w := c.w(i)
	if w>>23 != 0x122 || w>>5&31 != 31 || w&31 == 31 || w&31 == 27 {
		return 0, false
	}
	k := int64(w >> 10 & 0xFFF)
	if w>>22&1 == 1 {
		k <<= 12
	}
	return k, true
}

func (c arm64) move(i int) (int, bool) {
	w := c.w(i)
	switch {
	case w&0x7FE0FFE0 == 0x2A0003E0, w&0x1F800000 == 0x12800000: // MOV Rm; MOVZ, MOVN, MOVK
		return int(w & 31), true
	case w&0x7F800000 == 0x32000000 && w>>5&31 == 31: // ORR of the zero register and a constant
		return int(w & 31), true
	}
	m, ok := arm64mem(w)
	if !ok || !m.sp() || m.atomic {
		return 0, false
	}
	if !m.load || m.fp {
		return -1, true
	}
	return m.rt, m.rt2 < 0
}

// bitmask is the constant of a logical immediate
func bitmask(w uint32) uint64 {
	n, immr, imms := w>>22&1, w>>16&63, w>>10&63
	v := n<<6 | ^imms&63
	l := 0
	for v>>(l+1) != 0 {
		l++
	}
	size := 1 << l
	s, r := int(imms)&(size-1), int(immr)&(size-1)
	e := ones(s + 1)
	if r != 0 {
		e = (e>>r | e<<(size-r)) & ones(size)
	}
	for ; size < 64; size *= 2 {
		e |= e << size
	}
	return e
}

func (c arm64) step(i int, t *taint, width int, sext bool) string {
	w := c.w(i)
	rd, rn, rm := int(w&31), int(w>>5&31), int(w>>16&31)
	lim := ones(32)
	if w>>31 == 1 {
		lim = ones(64)
	}
	get := func(r int) uint64 { // of a register that may be the zero register (the stack pointer is never wrong)
		if r == 31 {
			return 0
		}
		return t.bits[r] & lim
	}
	put := func(r int, m uint64, pure bool) {
		if r != 31 {
			t.set(r, m&lim, pure)
		}
	}
	pure := func(r int) bool { return r != 31 && t.pure>>r&1 == 1 }
	// a compare of r with the constant k: harmless when the two extensions of the slot's value compare alike
	alike := func(r int, k uint64) bool {
		return sext && pure(r) && k < 1<<(width-1) && !c.signedUse(i)
	}
	if m, ok := arm64mem(w); ok {
		if m.base >= 0 && m.base != 31 && t.bits[m.base] != 0 {
			return "address"
		}
		if m.index >= 0 && m.index != 31 {
			x := t.bits[m.index]
			if m.windex {
				x &= ones(32)
			}
			if x != 0 {
				return "address"
			}
		}
		src := func(r int) bool { return r >= 0 && r != 31 && t.bits[r]&ones(8*m.size) != 0 }
		if !m.fp && (!m.load && (src(m.rt) || src(m.rt2)) || m.atomic && src(m.rt2)) {
			return fmt.Sprintf("%d-bit store", 8*m.size)
		}
		if m.load && !m.fp {
			lim = ones(64)
			put(m.rt, 0, false)
			if m.rt2 >= 0 && !m.atomic {
				put(m.rt2, 0, false)
			}
		} else if m.atomic {
			lim = ones(64)
			put(m.rt2, 0, false)
		}
		return ""
	}
	bits := 32
	if w>>31 == 1 {
		bits = 64
	}
	switch g := w >> 25 & 15; {
	case g == 8 || g == 9: // with a constant
		switch w >> 23 & 7 {
		case 0, 1: // ADR, ADRP
			lim = ones(64)
			put(rd, 0, false)
		case 2: // ADD, SUB
			k := uint64(w >> 10 & 0xFFF)
			if w>>22&1 == 1 {
				k <<= 12
			}
			m := get(rn)
			if w>>29&1 == 1 {
				if m != 0 && !(w>>30&1 == 1 && alike(rn, k)) {
					return fmt.Sprintf("%d-bit compare", bits)
				}
			}
			put(rd, up(m), k == 0 && pure(rn))
		case 3: // tagged addresses, minimum and maximum
			if get(rn) != 0 {
				return "minimum or maximum"
			}
			put(rd, 0, false)
		case 4: // AND, ORR, EOR, ANDS
			k, m := bitmask(w), get(rn)
			switch w >> 29 & 3 {
			case 0:
				put(rd, m&k, false)
			case 1:
				put(rd, m&^k, false)
			case 2:
				put(rd, m, false)
			case 3:
				if m&k != 0 {
					return fmt.Sprintf("%d-bit test", bits)
				}
				put(rd, 0, false)
			}
		case 5: // MOVN, MOVZ, MOVK
			m := uint64(0)
			if w>>29&3 == 3 {
				m = get(rd) &^ (0xFFFF << (16 * (w >> 21 & 3)))
			}
			put(rd, m, false)
		case 6: // SBFM, BFM, UBFM
			r, s := int(w>>16&63), int(w>>10&63)
			m, op := get(rn), w>>29&3
			var field uint64 // of the result
			top := 0
			if s >= r {
				m, field, top = m>>r&ones(s-r+1), ones(s-r+1), s-r
			} else {
				m, field, top = (m&ones(s+1))<<(bits-r), ones(s+1)<<(bits-r), bits-r+s
			}
			if op == 1 {
				m |= get(rd) &^ field
			}
			if op == 0 && m>>top&1 == 1 {
				m |= ^uint64(0) << top
			}
			put(rd, m, false)
		case 7: // EXTR
			m := get(rn) | get(rm)
			if m != 0 {
				m = lim
			}
			put(rd, m, false)
		}
	case g == 5 || g == 13: // with registers
		switch op := w >> 24 & 31; {
		case op == 10: // AND, ORR, EOR, ANDS, the second shifted
			n, sh := get(rm), int(w>>10&63)
			switch w >> 22 & 3 {
			case 0:
				n <<= sh
			case 1:
				n >>= sh
			case 2:
				if n>>(bits-1)&1 == 1 {
					n |= ^lim
				}
				n = uint64(int64(n) >> sh)
			case 3:
				if n != 0 && sh != 0 {
					n = lim
				}
			}
			m := (get(rn) | n) & lim
			if w>>29&3 == 3 && m != 0 {
				return fmt.Sprintf("%d-bit test", bits)
			}
			put(rd, m, w>>29&3 == 1 && w>>21&1 == 0 && rn == 31 && sh == 0 && pure(rm))
		case op == 11: // ADD, SUB, the second shifted or extended
			n := get(rm)
			if w>>21&1 == 0 {
				if sh := int(w >> 10 & 63); w>>22&3 == 0 {
					n <<= sh
				} else {
					n >>= sh
				}
			} else {
				opt := w >> 13 & 7
				f := 8 << (opt & 3)
				n &= ones(f)
				if opt >= 4 && n>>(f-1)&1 == 1 {
					n |= ^uint64(0) << (f - 1)
				}
				n <<= w >> 10 & 7
			}
			m := (get(rn) | n) & lim
			if w>>29&1 == 1 && m != 0 {
				return fmt.Sprintf("%d-bit compare", bits)
			}
			put(rd, up(m), false)
		case op == 26:
			switch w >> 21 & 7 {
			case 0: // with carry
				m := get(rn) | get(rm)
				if w>>29&1 == 1 && m != 0 {
					return fmt.Sprintf("%d-bit compare", bits)
				}
				put(rd, up(m), false)
			case 2: // a conditional compare
				m := get(rn)
				if w>>11&1 == 0 {
					m |= get(rm)
				}
				if m != 0 && !(w>>11&1 == 1 && w>>30&1 == 1 && alike(rn, uint64(rm))) {
					return fmt.Sprintf("%d-bit compare", bits)
				}
			case 4: // CSEL, CSINC, CSINV, CSNEG
				n := get(rm)
				if w>>10&1 == 1 {
					n = up(n)
				}
				put(rd, get(rn)|n, false)
			case 6:
				if w>>30&1 == 1 { // of one register
					m := get(rn)
					if m != 0 {
						if w>>10&63 >= 4 {
							return "bit count"
						}
						m = lim
					}
					put(rd, m, false)
					break
				}
				switch o := w >> 10 & 63; {
				case o == 2 || o == 3:
					if get(rn)|get(rm) != 0 {
						return fmt.Sprintf("%d-bit division", bits)
					}
					put(rd, 0, false)
				case o >= 8 && o <= 11:
					if get(rm)&63 != 0 {
						return "shift count"
					}
					m := get(rn)
					if o == 8 {
						m = up(m)
					} else if m != 0 {
						m = lim
					}
					put(rd, m, false)
				default: // checksums and the rest
					if get(rn)|get(rm) != 0 {
						return "two-operand instruction"
					}
					put(rd, 0, false)
				}
			}
		case op == 27: // multiplications
			ra := int(w >> 10 & 31)
			o := w >> 21 & 7
			n := get(rn) | get(rm)
			if o == 1 || o == 5 {
				n &= ones(32)
			} else if o != 0 && n != 0 {
				return "high multiplication"
			}
			put(rd, up(n|get(ra)), false)
		}
	case g == 7 || g == 15:
		switch {
		case w&0x5F20FC00 == 0x1E200000: // between the floating-point and the general registers
			if o := w >> 16 & 7; o == 2 || o == 3 || o == 7 {
				if get(rn) != 0 {
					return fmt.Sprintf("%d-bit conversion", bits)
				}
			} else {
				lim = ones(64)
				put(rd, 0, false)
			}
		case w&0x9FE0FC00 == 0x0E003C00, w&0x9FE0FC00 == 0x0E002C00: // UMOV, SMOV
			lim = ones(64)
			put(rd, 0, false)
		case w&0xBFE0FC00 == 0x0E000C00, w&0xFFE0FC00 == 0x4E001C00: // DUP, INS of a general register
			lim = ones(64)
			if rm != 0 {
				lim = ones(8 << tz(uint64(rm)))
			}
			if get(rn) != 0 {
				return "vector move"
			}
		}
	default: // branches and the system's
		switch {
		case w>>25&0x3F == 0x1A:
			if get(rd) != 0 && !(sext && pure(rd)) {
				return fmt.Sprintf("%d-bit test for zero", bits)
			}
		case w>>25&0x3F == 0x1B:
			b := w>>19&31 | w>>31<<5
			if rd != 31 && t.bits[rd]>>b&1 == 1 {
				return "bit test"
			}
		case w>>20 == 0xD53:
			lim = ones(64)
			put(rd, 0, false)
		}
	}
	return ""
}

// signedUse says whether the flags instruction i sets are read by a signed condition, or may be
func (c arm64) signedUse(i int) bool {
	seen := map[int]bool{}
	work := []int{i + 1}
	for len(work) > 0 {
		j := work[len(work)-1]
		work = work[:len(work)-1]
		if j < 0 || j >= c.len() || seen[j] {
			continue
		}
		seen[j] = true
		if len(seen) > 64 {
			return true
		}
		w := c.w(j)
		g, cond := w>>25&15, -1
		switch {
		case w>>24 == 0x54:
			cond = int(w & 15)
		case (g == 5 || g == 13) && w>>24&31 == 26 && (w>>21&7 == 4 || w>>21&7 == 2): // conditional select, compare
			cond = int(w >> 12 & 15)
		}
		if cond > 3 && cond != 8 && cond != 9 && cond < 14 { // not EQ NE HS LO HI LS AL
			return true
		}
		if f := c.flow(j); f.isCall || f.ret || f.indirect {
			continue
		} else {
			sets := (g == 8 || g == 9) && (w>>23&7 == 2 && w>>29&1 == 1 || w>>23&7 == 4 && w>>29&3 == 3) ||
				(g == 5 || g == 13) && (w>>24&31 == 10 && w>>29&3 == 3 || w>>24&31 == 11 && w>>29&1 == 1)
			if sets {
				continue
			}
			if f.next {
				work = append(work, j+1)
			}
			if f.jump != 0 {
				work = append(work, int(int64(f.jump-c.base)/4))
			}
		}
	}
	return false
}

func (c arm64) def(i, reg int) (state, []int, bool) {
	w := c.w(i)
	rd, rn, rm := int(w&31), int(w>>5&31), int(w>>16&31)
	plain := wide // a general result of the instruction's width
	x := w>>31 == 1
	if !x {
		plain.zx = 32
	}
	if m, ok := arm64mem(w); ok {
		if m.atomic && !m.load && m.rt2 == reg {
			return state{zx: 32, sx: 65}, nil, true
		}
		if !m.load || m.fp || m.rt != reg && (m.rt2 != reg || m.atomic) {
			return wide, nil, false
		}
		switch {
		case m.size == 8:
			return wide, nil, true
		case m.signed && m.size < 4 && w>>22&3 == 3 && w>>27&7 == 7: // the sign to 32 bits alone
			return state{zx: 32, sx: 65}, nil, true
		case m.signed:
			return state{zx: 65, sx: 8 * m.size}, nil, true
		}
		return state{zx: 8 * m.size, sx: 8*m.size + 1}, nil, true
	}
	if rd != reg {
		return wide, nil, false
	}
	switch g := w >> 25 & 15; {
	case g == 8 || g == 9:
		switch w >> 23 & 7 {
		case 2:
			if w>>29&1 == 1 && rd == 31 {
				return wide, nil, false
			}
			return plain, nil, true
		case 4:
			if k := bitmask(w); w>>29&3 == 0 && k>>63 == 0 {
				n := 0
				for k>>n != 0 {
					n++
				}
				if !x && n > 32 {
					n = 32
				}
				return state{zx: n, sx: n + 1}, nil, true
			}
			if k := bitmask(w); w>>29&3 == 1 && rn == 31 { // ORR of the zero register: a constant
				if !x {
					k &= ones(32)
				}
				return constant(k), nil, true
			}
			return plain, nil, true
		case 5:
			hw := int(w >> 21 & 3)
			switch w >> 29 & 3 {
			case 0:
				if x {
					return state{zx: 65, sx: 16*hw + 17, konst: true}, nil, true
				}
			case 2:
				return state{zx: 16*hw + 16, sx: 16*hw + 17}, nil, true
			case 3:
				if x && hw < 2 { // the constant's lower half: the rest as it was
					return wide, []int{reg}, true
				}
			}
			return plain, nil, true
		case 6:
			r, s := int(w>>16&63), int(w>>10&63)
			n := s + 1
			if s >= r {
				n = s - r + 1
			} else {
				n += 64 - r
				if !x {
					n -= 32
				}
			}
			switch w >> 29 & 3 {
			case 0:
				if !x {
					return state{zx: 32, sx: 65}, nil, true
				}
				return state{zx: 65, sx: n}, nil, true
			case 2:
				return state{zx: n, sx: n + 1}, nil, true
			}
			return plain, nil, true
		}
		return plain, nil, true
	case g == 5 || g == 13:
		switch op := w >> 24 & 31; {
		case w&0x7FE0FFE0 == 0x2A0003E0 && x:
			if rm == 31 {
				return state{zx: 0, sx: 1}, nil, true
			}
			return wide, []int{rm}, true
		case op == 26 && w>>21&7 == 2:
			return wide, nil, false
		case op == 26 && w>>21&7 == 4 && rn == 31 && rm == 31:
			if w>>30&1 == 0 {
				return state{zx: 1, sx: 2}, nil, true
			}
			return state{zx: plain.zx, sx: 1}, nil, true
		case op == 26 && w>>21&7 == 4 && x && w>>10&1 == 0 && w>>30&1 == 0 && rn != 31 && rm != 31:
			return wide, []int{rn, rm}, true
		case op == 26 && w>>21&7 == 6 && w>>30&1 == 1 && w>>10&63 >= 4:
			return state{zx: 7, sx: 8}, nil, true
		}
		return plain, nil, true
	case g == 7 || g == 15:
		if w&0x5F20FC00 == 0x1E200000 {
			if o := w >> 16 & 7; o != 2 && o != 3 && o != 7 {
				return plain, nil, true
			}
		}
		if w&0x9FE0FC00 == 0x0E003C00 { // UMOV
			if w>>30&1 == 0 {
				return state{zx: 32, sx: 33}, nil, true
			}
			return wide, nil, true
		}
		return wide, nil, false
	default:
		if w>>20 == 0xD53 {
			return wide, nil, true
		}
	}
	return wide, nil, false
}
