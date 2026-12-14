// fpref: the reference vectors of rv64i's floating point (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating point"),
// computed independently of go/arbace/rv64i/fp.ae: every value an exact rational (math/big's Rat and Int), every
// rounding by integer arithmetic on the scaled value (never big.Float's rounding, never the host's floating point), the
// special cases written again from the RISC-V ISA manual's F and D chapters (NaN-boxing, the canonical NaN, the five
// rounding modes, fflags with tininess after rounding, the 2019 fmin and fmax, feq quiet and flt and fle signalling, the
// saturating conversions' table). Built by TamaGo's go alone.
//
//	fpref [-seed N] [-n N] > VECTORS
//
// writes one vector a line, `OP RM A B C RESULT FLAGS` (hexadecimal 64-bit register values, RM and FLAGS in decimal), a
// single's operands and results as the 64-bit registers that hold them (NaN-boxed, or not to test the unboxing).
package main

import (
	"bufio"
	"flag"
	"fmt"
	"math/big"
	"math/rand/v2"
	"os"
	"strings"
)

const (
	nx = 1
	uf = 2
	of = 4
	dz = 8
	nv = 16
)

// fm is a format: the fraction's bits and the least normal exponent
type fm struct {
	bits, fb int
	emin     int
}

var (
	S = fm{32, 23, -126}
	D = fm{64, 52, -1022}
)

func (t fm) eb() int        { return t.bits - 1 - t.fb }
func (t fm) emax() int      { return 1 - t.emin }
func (t fm) bias() int      { return t.emax() }
func (t fm) expAll() uint64 { return 1<<t.eb() - 1 }
func (t fm) signb() uint64  { return 1 << (t.bits - 1) }
func (t fm) qnan() uint64 {
	return t.expAll()<<t.fb | 1<<(t.fb-1)
}
func (t fm) infb(neg bool) uint64 {
	r := t.expAll() << t.fb
	if neg {
		r |= t.signb()
	}
	return r
}
func (t fm) maxb(neg bool) uint64 { return t.infb(neg) - 1 }
func (t fm) zerob(neg bool) uint64 {
	if neg {
		return t.signb()
	}
	return 0
}

// the classes of a value
const (
	cZero = iota
	cFinite
	cInf
	cQNaN
	cSNaN
)

// val is a decoded value
type val struct {
	c   int
	neg bool
	q   *big.Rat // finite (and zero): the exact value
}

func (t fm) dec(x uint64) val {
	neg := x>>(t.bits-1)&1 == 1
	e := x >> t.fb & t.expAll()
	f := x & (1<<t.fb - 1)
	switch {
	case e == t.expAll() && f == 0:
		return val{c: cInf, neg: neg}
	case e == t.expAll() && f>>(t.fb-1) == 1:
		return val{c: cQNaN, neg: neg}
	case e == t.expAll():
		return val{c: cSNaN, neg: neg}
	case e == 0 && f == 0:
		return val{c: cZero, neg: neg, q: new(big.Rat)}
	}
	m := new(big.Int).SetUint64(f)
	ex := t.emin - t.fb
	if e != 0 {
		m.SetBit(m, t.fb, 1)
		ex = int(e) - t.bias() - t.fb
	}
	q := new(big.Rat).SetInt(m)
	q.Mul(q, pow2(ex))
	if neg {
		q.Neg(q)
	}
	return val{c: cFinite, neg: neg, q: q}
}

func (v val) nan() bool  { return v.c == cQNaN || v.c == cSNaN }
func (v val) snan() bool { return v.c == cSNaN }

func pow2(e int) *big.Rat {
	if e >= 0 {
		return new(big.Rat).SetInt(new(big.Int).Lsh(big.NewInt(1), uint(e)))
	}
	return new(big.Rat).SetFrac(big.NewInt(1), new(big.Int).Lsh(big.NewInt(1), uint(-e)))
}

// fraction classes of a scaled magnitude: exact, below a half, a half, above a half
const (
	fExact = iota
	fLow
	fHalf
	fHigh
)

// scaled is a positive magnitude's floor times 2^s and the class of the rest
type scaled func(s int) (*big.Int, int)

func ratScaled(a *big.Rat) scaled {
	return func(s int) (*big.Int, int) {
		x := new(big.Rat).Mul(a, pow2(s))
		n, r := new(big.Int).QuoRem(x.Num(), x.Denom(), new(big.Int))
		if r.Sign() == 0 {
			return n, fExact
		}
		c := new(big.Int).Lsh(r, 1).Cmp(x.Denom())
		return n, fLow + c + 1
	}
}

// sqrtScaled is the root of a: floor(sqrt(a*4^s)) by the integer root of its floor, the rest by squaring the half point
func sqrtScaled(a *big.Rat) scaled {
	return func(s int) (*big.Int, int) {
		x := new(big.Rat).Mul(a, pow2(2*s))
		fl := new(big.Int).Quo(x.Num(), x.Denom())
		n := new(big.Int).Sqrt(fl)
		sq := new(big.Rat).SetInt(new(big.Int).Mul(n, n))
		if sq.Cmp(x) == 0 {
			return n, fExact
		}
		h := new(big.Int).Add(new(big.Int).Lsh(n, 1), big.NewInt(1))
		hh := new(big.Rat).SetInt(new(big.Int).Mul(h, h))
		c := hh.Cmp(new(big.Rat).Mul(x, big.NewRat(4, 1)))
		// (n + 1/2)^2 against x: above means the rest is below a half
		return n, fLow + 1 - c
	}
}

// roundMag rounds a magnitude's floor n up by one or not, by the mode, the sign and the rest's class
func roundMag(n *big.Int, cls int, neg bool, rm uint32) *big.Int {
	up := false
	switch cls {
	case fExact:
		return n
	}
	switch rm {
	case 0:
		up = cls == fHigh || (cls == fHalf && n.Bit(0) == 1)
	case 1:
	case 2:
		up = neg
	case 3:
		up = !neg
	case 4:
		up = cls == fHigh || cls == fHalf
	default:
		panic("rm")
	}
	if up {
		return new(big.Int).Add(n, big.NewInt(1))
	}
	return n
}

func ilog2(a *big.Rat) int {
	e := a.Num().BitLen() - a.Denom().BitLen()
	for a.Cmp(pow2(e)) < 0 {
		e--
	}
	for a.Cmp(pow2(e+1)) >= 0 {
		e++
	}
	return e
}

// rnd is a positive magnitude (given by sc, its exponent e = floor(log2)) of the sign rounded to the format
func (t fm) rnd(sc scaled, e int, neg bool, rm uint32) (uint64, uint32) {
	p := t.fb + 1
	n0, c0 := sc(p - 1 - e)
	n := roundMag(n0, c0, neg, rm)
	ue := e
	if n.BitLen() > p {
		ue++
		n.Rsh(n, 1)
	}
	sgn := t.zerob(neg)
	if ue > t.emax() {
		if rm == 0 || rm == 4 || (rm == 3 && !neg) || (rm == 2 && neg) {
			return t.infb(neg), of | nx
		}
		return t.maxb(neg), of | nx
	}
	if e >= t.emin {
		var fl uint32
		if c0 != fExact {
			fl = nx
		}
		frac := new(big.Int).Sub(n, new(big.Int).Lsh(big.NewInt(1), uint(t.fb))).Uint64()
		return sgn | uint64(ue+t.bias())<<t.fb | frac, fl
	}
	m0, c1 := sc(t.fb - t.emin)
	m := roundMag(m0, c1, neg, rm)
	var fl uint32
	if c1 != fExact {
		fl = nx
		if ue < t.emin {
			fl |= uf
		}
	}
	return sgn | m.Uint64(), fl
}

// rat is an exact rational rounded (a zero: +0, -0 rounding down)
func (t fm) rat(q *big.Rat, rm uint32) (uint64, uint32) {
	if q.Sign() == 0 {
		return t.zerob(rm == 2), 0
	}
	a := new(big.Rat).Abs(q)
	return t.rnd(ratScaled(a), ilog2(a), q.Sign() < 0, rm)
}

// ---------------------------------------------------------------------------------------------------------------------
// the operations

type res struct {
	r  uint64
	fl uint32
}

func (t fm) nanRes(fl uint32) res { return res{t.qnan(), fl} }

func anySNaN(vs ...val) bool {
	for _, v := range vs {
		if v.snan() {
			return true
		}
	}
	return false
}

func anyNaN(vs ...val) bool {
	for _, v := range vs {
		if v.nan() {
			return true
		}
	}
	return false
}

func (t fm) addOp(x, y uint64, sub bool, rm uint32) res {
	a, b := t.dec(x), t.dec(y)
	if anyNaN(a, b) {
		if anySNaN(a, b) {
			return t.nanRes(nv)
		}
		return t.nanRes(0)
	}
	bneg := b.neg != sub
	if a.c == cInf || b.c == cInf {
		if a.c == cInf && b.c == cInf {
			if a.neg != bneg {
				return t.nanRes(nv)
			}
			return res{t.infb(a.neg), 0}
		}
		if a.c == cInf {
			return res{t.infb(a.neg), 0}
		}
		return res{t.infb(bneg), 0}
	}
	if a.c == cZero && b.c == cZero && a.neg == bneg {
		return res{t.zerob(a.neg), 0}
	}
	bq := b.q
	if sub {
		bq = new(big.Rat).Neg(bq)
	}
	r, fl := t.rat(new(big.Rat).Add(a.q, bq), rm)
	return res{r, fl}
}

func (t fm) mulOp(x, y uint64, rm uint32) res {
	a, b := t.dec(x), t.dec(y)
	if anyNaN(a, b) {
		if anySNaN(a, b) {
			return t.nanRes(nv)
		}
		return t.nanRes(0)
	}
	s := a.neg != b.neg
	if (a.c == cInf && b.c == cZero) || (a.c == cZero && b.c == cInf) {
		return t.nanRes(nv)
	}
	if a.c == cInf || b.c == cInf {
		return res{t.infb(s), 0}
	}
	if a.c == cZero || b.c == cZero {
		return res{t.zerob(s), 0}
	}
	r, fl := t.rat(new(big.Rat).Mul(a.q, b.q), rm)
	return res{r, fl}
}

func (t fm) divOp(x, y uint64, rm uint32) res {
	a, b := t.dec(x), t.dec(y)
	if anyNaN(a, b) {
		if anySNaN(a, b) {
			return t.nanRes(nv)
		}
		return t.nanRes(0)
	}
	s := a.neg != b.neg
	switch {
	case a.c == cInf && b.c == cInf, a.c == cZero && b.c == cZero:
		return t.nanRes(nv)
	case a.c == cInf:
		return res{t.infb(s), 0}
	case b.c == cInf:
		return res{t.zerob(s), 0}
	case b.c == cZero:
		return res{t.infb(s), dz}
	case a.c == cZero:
		return res{t.zerob(s), 0}
	}
	r, fl := t.rat(new(big.Rat).Quo(a.q, b.q), rm)
	return res{r, fl}
}

func (t fm) sqrtOp(x uint64, rm uint32) res {
	a := t.dec(x)
	switch {
	case a.snan():
		return t.nanRes(nv)
	case a.nan():
		return t.nanRes(0)
	case a.c == cZero:
		return res{x, 0}
	case a.neg:
		return t.nanRes(nv)
	case a.c == cInf:
		return res{x, 0}
	}
	e := ilog2(a.q)
	if e < 0 {
		e -= 1
	}
	r, fl := t.rnd(sqrtScaled(a.q), e/2, false, rm)
	return res{r, fl}
}

// fmaOp: np negates the product, nc the addend (fmadd, fmsub, fnmsub, fnmadd: 00, 01, 10, 11)
func (t fm) fmaOp(x, y, z uint64, np, nc bool, rm uint32) res {
	a, b, c := t.dec(x), t.dec(y), t.dec(z)
	if (a.c == cInf && b.c == cZero) || (a.c == cZero && b.c == cInf) {
		return t.nanRes(nv) // even when c is a quiet NaN (the manual)
	}
	if anyNaN(a, b, c) {
		if anySNaN(a, b, c) {
			return t.nanRes(nv)
		}
		return t.nanRes(0)
	}
	ps := (a.neg != b.neg) != np
	cs := c.neg != nc
	pinf := a.c == cInf || b.c == cInf
	if pinf && c.c == cInf && ps != cs {
		return t.nanRes(nv)
	}
	if pinf {
		return res{t.infb(ps), 0}
	}
	if c.c == cInf {
		return res{t.infb(cs), 0}
	}
	pz := a.c == cZero || b.c == cZero
	if pz && c.c == cZero && ps == cs {
		return res{t.zerob(ps), 0}
	}
	p := new(big.Rat).Mul(a.q, b.q)
	if np {
		p.Neg(p)
	}
	cq := new(big.Rat).Set(c.q)
	if nc {
		cq.Neg(cq)
	}
	r, fl := t.rat(p.Add(p, cq), rm)
	return res{r, fl}
}

// order: -1, 0, 1 for two non-NaNs, -0 below +0 when `signedZero`
func order(a, b val, signedZero bool) int {
	if a.c == cZero && b.c == cZero {
		if !signedZero || a.neg == b.neg {
			return 0
		}
		if a.neg {
			return -1
		}
		return 1
	}
	key := func(v val) (int, *big.Rat) {
		switch {
		case v.c == cInf && v.neg:
			return -1, nil
		case v.c == cInf:
			return 1, nil
		}
		return 0, v.q
	}
	ka, qa := key(a)
	kb, qb := key(b)
	if ka != kb {
		if ka < kb {
			return -1
		}
		return 1
	}
	if ka != 0 {
		return 0
	}
	return qa.Cmp(qb)
}

func (t fm) minmaxOp(x, y uint64, max bool) res {
	a, b := t.dec(x), t.dec(y)
	var fl uint32
	if anySNaN(a, b) {
		fl = nv
	}
	if a.nan() && b.nan() {
		return t.nanRes(fl)
	}
	if a.nan() {
		return res{y, fl}
	}
	if b.nan() {
		return res{x, fl}
	}
	o := order(a, b, true)
	if (o < 0) == !max || o == 0 {
		return res{x, fl}
	}
	return res{y, fl}
}

func (t fm) cmpOp(x, y uint64, op string) res {
	a, b := t.dec(x), t.dec(y)
	if anyNaN(a, b) {
		if op != "feq" || anySNaN(a, b) {
			return res{0, nv}
		}
		return res{0, 0}
	}
	o := order(a, b, false)
	r := map[string]bool{"feq": o == 0, "flt": o < 0, "fle": o <= 0}[op]
	if r {
		return res{1, 0}
	}
	return res{0, 0}
}

func (t fm) classOp(x uint64) res {
	a := t.dec(x)
	sub := a.c == cFinite && x>>t.fb&t.expAll() == 0
	var i int
	switch {
	case a.c == cInf && a.neg:
		i = 0
	case a.c == cFinite && a.neg && !sub:
		i = 1
	case a.c == cFinite && a.neg:
		i = 2
	case a.c == cZero && a.neg:
		i = 3
	case a.c == cZero:
		i = 4
	case a.c == cFinite && sub:
		i = 5
	case a.c == cFinite:
		i = 6
	case a.c == cInf:
		i = 7
	case a.c == cSNaN:
		i = 8
	default:
		i = 9
	}
	return res{1 << i, 0}
}

func (t fm) sgnjOp(x, y uint64, op string) res {
	sb := t.signb()
	s := y & sb
	switch op {
	case "fsgnjn":
		s = ^y & sb
	case "fsgnjx":
		s = (x ^ y) & sb
	}
	return res{x&^sb | s, 0}
}

// toIntOp: fcvt to an integer of `w` bits, signed or not; the register's value
func (t fm) toIntOp(x uint64, w int, signed bool, rm uint32) res {
	a := t.dec(x)
	var lo, hi *big.Int
	if signed {
		hi = new(big.Int).Sub(new(big.Int).Lsh(big.NewInt(1), uint(w-1)), big.NewInt(1))
		lo = new(big.Int).Neg(new(big.Int).Lsh(big.NewInt(1), uint(w-1)))
	} else {
		hi = new(big.Int).Sub(new(big.Int).Lsh(big.NewInt(1), uint(w)), big.NewInt(1))
		lo = new(big.Int)
	}
	var n *big.Int
	var fl uint32
	switch {
	case a.nan(), a.c == cInf && !a.neg:
		n, fl = hi, nv
	case a.c == cInf:
		n, fl = lo, nv
	case a.c == cZero:
		n = new(big.Int)
	default:
		mag := new(big.Rat).Abs(a.q)
		f, c := ratScaled(mag)(0)
		m := roundMag(f, c, a.neg, rm)
		if a.neg {
			m = new(big.Int).Neg(m)
		}
		switch {
		case m.Cmp(lo) < 0:
			n, fl = lo, nv
		case m.Cmp(hi) > 0:
			n, fl = hi, nv
		default:
			n = m
			if c != fExact {
				fl = nx
			}
		}
	}
	// the register: two's complement of w bits, then sign-extended from bit w-1 (32-bit results; also wu's)
	u := new(big.Int).And(n, new(big.Int).Sub(new(big.Int).Lsh(big.NewInt(1), uint(w)), big.NewInt(1))).Uint64()
	if w == 32 && u>>31 == 1 {
		u |= 0xffffffff00000000
	}
	return res{u, fl}
}

func (t fm) fromIntOp(x uint64, w int, signed bool, rm uint32) res {
	v := new(big.Int).SetUint64(x)
	if w == 32 {
		v.SetUint64(x & 0xffffffff)
		if signed && x&0x80000000 != 0 {
			v.Sub(v, new(big.Int).Lsh(big.NewInt(1), 32))
		}
	} else if signed && x>>63 == 1 {
		v.Sub(v, new(big.Int).Lsh(big.NewInt(1), 64))
	}
	q := new(big.Rat).SetInt(v)
	if q.Sign() == 0 {
		return res{0, 0}
	}
	r, fl := t.rat(q, rm)
	return res{r, fl}
}

func cvtOp(from, to fm, x uint64, rm uint32) res {
	a := from.dec(x)
	switch {
	case a.snan():
		return to.nanRes(nv)
	case a.nan():
		return to.nanRes(0)
	case a.c == cInf:
		return res{to.infb(a.neg), 0}
	case a.c == cZero:
		return res{to.zerob(a.neg), 0}
	}
	r, fl := to.rat(a.q, rm)
	return res{r, fl}
}

// ---------------------------------------------------------------------------------------------------------------------
// the register view of singles

const boxHi = 0xffffffff00000000

func unbox(r uint64) uint64 {
	if r&boxHi != boxHi {
		return S.qnan()
	}
	return r & 0xffffffff
}

func box(r res) res { return res{boxHi | r.r, r.fl} }

// op is an instruction's operation on register values
type op struct {
	name  string
	nargs int
	rm    bool // takes a rounding mode
	src   fm   // the operands' format (D for integer sources: 64-bit registers)
	intIn bool // the operand is an integer register
	f     func(a, b, c uint64, rm uint32) res
}

func ops() []op {
	var l []op
	for _, t := range []fm{S, D} {
		t := t
		sfx := ".s"
		if t == D {
			sfx = ".d"
		}
		// in: a register as the format's bits; out: the result as a register
		in := func(r uint64) uint64 { return r }
		out := func(r res) res { return r }
		if t == S {
			in = unbox
			out = box
		}
		l = append(l,
			op{"fadd" + sfx, 2, true, t, false, func(a, b, c uint64, rm uint32) res { return out(t.addOp(in(a), in(b), false, rm)) }},
			op{"fsub" + sfx, 2, true, t, false, func(a, b, c uint64, rm uint32) res { return out(t.addOp(in(a), in(b), true, rm)) }},
			op{"fmul" + sfx, 2, true, t, false, func(a, b, c uint64, rm uint32) res { return out(t.mulOp(in(a), in(b), rm)) }},
			op{"fdiv" + sfx, 2, true, t, false, func(a, b, c uint64, rm uint32) res { return out(t.divOp(in(a), in(b), rm)) }},
			op{"fsqrt" + sfx, 1, true, t, false, func(a, b, c uint64, rm uint32) res { return out(t.sqrtOp(in(a), rm)) }},
			op{"fmadd" + sfx, 3, true, t, false, func(a, b, c uint64, rm uint32) res {
				return out(t.fmaOp(in(a), in(b), in(c), false, false, rm))
			}},
			op{"fmsub" + sfx, 3, true, t, false, func(a, b, c uint64, rm uint32) res {
				return out(t.fmaOp(in(a), in(b), in(c), false, true, rm))
			}},
			op{"fnmsub" + sfx, 3, true, t, false, func(a, b, c uint64, rm uint32) res {
				return out(t.fmaOp(in(a), in(b), in(c), true, false, rm))
			}},
			op{"fnmadd" + sfx, 3, true, t, false, func(a, b, c uint64, rm uint32) res {
				return out(t.fmaOp(in(a), in(b), in(c), true, true, rm))
			}},
			op{"fmin" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return out(t.minmaxOp(in(a), in(b), false)) }},
			op{"fmax" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return out(t.minmaxOp(in(a), in(b), true)) }},
			op{"feq" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return t.cmpOp(in(a), in(b), "feq") }},
			op{"flt" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return t.cmpOp(in(a), in(b), "flt") }},
			op{"fle" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return t.cmpOp(in(a), in(b), "fle") }},
			op{"fclass" + sfx, 1, false, t, false, func(a, b, c uint64, rm uint32) res { return t.classOp(in(a)) }},
			op{"fsgnj" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return out(t.sgnjOp(in(a), in(b), "fsgnj")) }},
			op{"fsgnjn" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return out(t.sgnjOp(in(a), in(b), "fsgnjn")) }},
			op{"fsgnjx" + sfx, 2, false, t, false, func(a, b, c uint64, rm uint32) res { return out(t.sgnjOp(in(a), in(b), "fsgnjx")) }},
		)
		for _, ic := range []struct {
			n      string
			w      int
			signed bool
		}{{"w", 32, true}, {"wu", 32, false}, {"l", 64, true}, {"lu", 64, false}} {
			ic := ic
			l = append(l,
				op{"fcvt." + ic.n + sfx, 1, true, t, false, func(a, b, c uint64, rm uint32) res { return t.toIntOp(in(a), ic.w, ic.signed, rm) }},
				op{"fcvt" + sfx + "." + ic.n, 1, true, t, true, func(a, b, c uint64, rm uint32) res { return out(t.fromIntOp(a, ic.w, ic.signed, rm)) }},
			)
		}
	}
	l = append(l,
		op{"fcvt.s.d", 1, true, D, false, func(a, b, c uint64, rm uint32) res { return box(cvtOp(D, S, a, rm)) }},
		op{"fcvt.d.s", 1, true, S, false, func(a, b, c uint64, rm uint32) res { return cvtOp(S, D, unbox(a), rm) }},
		op{"fmv.x.w", 1, false, S, false, func(a, b, c uint64, rm uint32) res {
			r := a & 0xffffffff
			if r>>31 == 1 {
				r |= boxHi
			}
			return res{r, 0}
		}},
		op{"fmv.w.x", 1, false, S, true, func(a, b, c uint64, rm uint32) res { return res{boxHi | a&0xffffffff, 0} }},
		op{"fmv.x.d", 1, false, D, false, func(a, b, c uint64, rm uint32) res { return res{a, 0} }},
		op{"fmv.d.x", 1, false, D, true, func(a, b, c uint64, rm uint32) res { return res{a, 0} }},
	)
	return l
}

// ---------------------------------------------------------------------------------------------------------------------
// the operands

// pool is the format's interesting values (as the format's bits): the specials, the boundaries, integers near the
// conversions' limits, and values whose operations round near the subnormal and overflow thresholds
func (t fm) pool() []uint64 {
	var p []uint64
	add := func(x uint64) { p = append(p, x, x^t.signb()) }
	one := t.must(big.NewRat(1, 1))
	add(0)
	add(1)                     // the least subnormal
	add(2)                     //
	add(3)                     //
	add(1<<t.fb - 1)           // the largest subnormal
	add(1 << (t.fb - 1))       // a subnormal half of the least normal
	add(1 << t.fb)             // the least normal
	add(1<<t.fb + 1)           //
	add(t.maxb(false))         // the largest finite
	add(t.maxb(false) - 1)     //
	add(t.infb(false))         //
	add(one)                   //
	add(one - 1)               // 1 - ulp/2
	add(one + 1)               // 1 + ulp
	add(t.qnan())              // the canonical NaN
	add(t.qnan() | 0x5)        // a quiet NaN with a payload
	add(t.expAll()<<t.fb | 1)  // a signalling NaN
	add(t.expAll()<<t.fb | 42) //
	for _, q := range []*big.Rat{big.NewRat(1, 2), big.NewRat(3, 2), big.NewRat(5, 2), big.NewRat(7, 2), big.NewRat(2, 1),
		big.NewRat(3, 1), big.NewRat(1, 3), big.NewRat(10, 1), big.NewRat(1, 10), big.NewRat(255, 256)} {
		add(t.must(q))
	}
	// the conversions' limits: 2^31, 2^32, 2^63, 2^64 and their neighbours in the format
	for _, e := range []int{31, 32, 63, 64} {
		x := t.must(pow2(e))
		add(x)
		add(x - 1)
		add(x + 1)
		add(t.must(new(big.Rat).Sub(pow2(e), big.NewRat(1, 2))))
		add(t.must(new(big.Rat).Add(pow2(e), big.NewRat(1, 2))))
	}
	// powers near the ends of the range
	for _, e := range []int{t.emin, t.emin + 1, t.emin - 1, t.emin / 2, t.emin/2 - 1, t.emin/2 - t.fb, t.emax(), t.emax() - 1, t.emax() / 2, t.emax()/2 + 1} {
		if e >= t.emin-t.fb && e <= t.emax() {
			add(t.must(pow2(e)))
		}
	}
	return p
}

// must is the format's value nearest q (to nearest even)
func (t fm) must(q *big.Rat) uint64 {
	r, _ := t.rat(q, 0)
	return r
}

// rand is a random value: random bits, or a random significand at an exponent drawn near the interesting ones
func (t fm) rand(r *rand.Rand, p []uint64) uint64 {
	switch r.IntN(6) {
	case 0:
		return p[r.IntN(len(p))]
	case 1:
		return r.Uint64() & (1<<t.bits - 1)
	case 2:
		// a value near 1, 2^31, 2^63, or the subnormal threshold's square root
		bases := []int{0, 0, 30, 31, 32, 62, 63, 64, t.emin / 2, t.emax() / 2}
		e := bases[r.IntN(len(bases))] + r.IntN(5) - 2
		return t.withExp(r, e)
	case 3:
		// a small value
		return t.withExp(r, t.emin-t.fb+r.IntN(2*t.fb+4))
	case 4:
		// a large value
		return t.withExp(r, t.emax()-r.IntN(t.fb+4))
	}
	// a value with few significant bits (exact results, ties)
	e := r.IntN(20) - 10
	m := uint64(r.IntN(64) + 1)
	q := new(big.Rat).Mul(new(big.Rat).SetInt64(int64(m)), pow2(e))
	if r.IntN(2) == 0 {
		q.Neg(q)
	}
	return t.must(q)
}

func (t fm) withExp(r *rand.Rand, e int) uint64 {
	if e < t.emin-t.fb {
		e = t.emin - t.fb
	}
	if e > t.emax() {
		e = t.emax()
	}
	s := r.Uint64() & (1<<t.fb - 1)
	var x uint64
	if e >= t.emin {
		x = uint64(e+t.bias())<<t.fb | s
	} else {
		x = s >> (t.emin - e) // a subnormal of about that size
		if x == 0 {
			x = 1
		}
	}
	if r.IntN(2) == 0 {
		x |= t.signb()
	}
	return x
}

// reg is a single's register: NaN-boxed, or (one time in sixteen) with an upper half that is not all ones
func reg(r *rand.Rand, t fm, x uint64) uint64 {
	if t != S {
		return x
	}
	if r.IntN(16) == 0 {
		hi := r.Uint64() & boxHi
		if hi == boxHi {
			hi = 0
		}
		return hi | x
	}
	return boxHi | x
}

// intRand is an integer register's value: limits, small values, random bits
func intRand(r *rand.Rand) uint64 {
	lim := []uint64{0, 1, 2, 3, 0xffffffffffffffff, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000000, 0x7fffffffffffffff,
		0x8000000000000000, 0xffffffff80000000, 0x00ffffff, 0x01000001, 0x01000003, 0x0020000000000001, 0x0020000000000003,
		0xfffffffffffff801, 0x7ffffffffffffc00, 0x7ffffffffffffe00, 0xfffffffffffffbff}
	switch r.IntN(4) {
	case 0:
		return lim[r.IntN(len(lim))]
	case 1:
		return uint64(r.IntN(2000)) - 1000
	case 2:
		return r.Uint64() >> r.IntN(64)
	}
	return r.Uint64()
}

// crafted cases: tininess after rounding, the overflow threshold in each mode, exact cancellations, the invalid product
// with a quiet NaN addend
func crafted(t fm) [][3]uint64 {
	m := t.must
	minN := uint64(1) << t.fb
	below1 := m(big.NewRat(1, 1)) - 1 // 1 - 2^-p
	above1 := m(big.NewRat(1, 1)) + 1 // 1 + 2^-(p-1)
	maxSub := minN - 1
	half := t.emin / 2
	c := [][3]uint64{
		{below1, minN, 0},                                 // 2^emin (1 - 2^-p): a tie; tiny after rounding (exact unbounded)
		{above1, maxSub, 0},                               // 2^emin (1 - 2^-2(p-1)): rounds to 2^emin unbounded, not tiny at RNE
		{m(pow2(half)), m(pow2(t.emin - half)), 0},        // exactly 2^emin
		{m(pow2(half - 1)), m(pow2(t.emin - half)), 0},    // 2^(emin-1), exact subnormal
		{t.maxb(false), m(big.NewRat(2, 1)), 0},           // overflow
		{t.maxb(false), m(big.NewRat(1, 1)) + 1, 0},       // just over the largest
		{m(big.NewRat(1, 1)), m(big.NewRat(1, 1)), 0},     //
		{m(big.NewRat(3, 1)), m(big.NewRat(1, 3)), 0},     //
		{t.infb(false), 0, t.qnan()},                      // the invalid product with a quiet NaN
		{0, t.infb(true), t.qnan()},                       //
		{m(big.NewRat(1, 1)), m(big.NewRat(1, 1)), m(big.NewRat(-1, 1))}, // an exact zero sum
		{m(pow2(-(t.fb + 1))), m(pow2(-(t.fb + 1))) ^ t.signb(), m(big.NewRat(1, 1))},
	}
	// signed zeros, equal values, NaNs and infinities in both orders (fmin, fmax, the comparisons, the sums)
	one, snan, qnan := m(big.NewRat(1, 1)), t.expAll()<<t.fb|1, t.qnan()
	sp := []uint64{0, t.signb(), one, one ^ t.signb(), snan, qnan, t.infb(false), t.infb(true), 1, 1 ^ t.signb()}
	for _, x := range sp {
		for _, y := range sp {
			c = append(c, [3]uint64{x, y, 0}, [3]uint64{x, y, t.signb()})
		}
	}
	// fma: 2^emin - 2^k and 2^emin + 2^k, k around emin - p (the unbounded spacing below 2^emin is 2^(emin-p), the
	// subnormals' 2^(emin-p+1)): tiny or not after rounding, by the mode
	p := t.fb + 1
	for k := t.emin - p - 3; k <= t.emin-p+2; k++ {
		h := k / 2
		x, y := m(pow2(h)), m(pow2(k-h))
		c = append(c, [3]uint64{x, y ^ t.signb(), minN}, [3]uint64{x, y, minN}, [3]uint64{x, y, maxSub},
			[3]uint64{x ^ t.signb(), y, minN ^ t.signb()})
	}
	return c
}

// vec is a vector
type vec struct {
	op         op
	rm         uint32
	a, b, c, r uint64
	fl         uint32
}

// vectors is every operation's vectors: for each rounding mode, the pool's values (paired along diagonals), the crafted
// cases, then n random ones
func vectors(seed uint64, n int) []vec {
	r := rand.New(rand.NewPCG(seed, seed^0x9e3779b97f4a7c15))
	pools := map[fm][]uint64{S: S.pool(), D: D.pool()}
	var l []vec
	emit := func(o op, rm uint32, a, b, c uint64) {
		x := o.f(a, b, c, rm)
		l = append(l, vec{o, rm, a, b, c, x.r, x.fl})
	}
	for _, o := range ops() {
		rms := []uint32{0}
		if o.rm {
			rms = []uint32{0, 1, 2, 3, 4}
		}
		t := o.src
		p := pools[t]
		for _, rm := range rms {
			for i, x := range p {
				if o.intIn {
					break
				}
				y := p[(i*7+3)%len(p)]
				z := p[(i*13+5)%len(p)]
				emit(o, rm, reg(r, t, x), reg(r, t, y), reg(r, t, z))
			}
			if o.nargs >= 2 && !o.intIn {
				for _, cc := range crafted(t) {
					emit(o, rm, reg(r, t, cc[0]), reg(r, t, cc[1]), reg(r, t, cc[2]))
				}
			}
			for k := 0; k < n; k++ {
				var a, b, c uint64
				if o.intIn {
					a = intRand(r)
				} else {
					a, b, c = reg(r, t, t.rand(r, p)), reg(r, t, t.rand(r, p)), reg(r, t, t.rand(r, p))
				}
				if o.nargs < 3 {
					c = 0
				}
				if o.nargs < 2 {
					b = 0
				}
				emit(o, rm, a, b, c)
			}
		}
	}
	return l
}

// the programs' groups (test/asm/rv64i/fp-GROUP.s)
var groups = map[string][]string{
	"arith-s": {"fadd.s", "fsub.s", "fmul.s", "fdiv.s", "fsqrt.s"},
	"arith-d": {"fadd.d", "fsub.d", "fmul.d", "fdiv.d", "fsqrt.d"},
	"fma-s":   {"fmadd.s", "fmsub.s", "fnmsub.s", "fnmadd.s"},
	"fma-d":   {"fmadd.d", "fmsub.d", "fnmsub.d", "fnmadd.d"},
	"cmp": {"fmin.s", "fmax.s", "feq.s", "flt.s", "fle.s", "fclass.s", "fsgnj.s", "fsgnjn.s", "fsgnjx.s",
		"fmin.d", "fmax.d", "feq.d", "flt.d", "fle.d", "fclass.d", "fsgnj.d", "fsgnjn.d", "fsgnjx.d",
		"fmv.x.w", "fmv.w.x", "fmv.x.d", "fmv.d.x"},
	"cvt-int": {"fcvt.w.s", "fcvt.wu.s", "fcvt.l.s", "fcvt.lu.s", "fcvt.w.d", "fcvt.wu.d", "fcvt.l.d", "fcvt.lu.d"},
	"cvt-fp":  {"fcvt.s.w", "fcvt.s.wu", "fcvt.s.l", "fcvt.s.lu", "fcvt.d.w", "fcvt.d.wu", "fcvt.d.l", "fcvt.d.lu", "fcvt.s.d", "fcvt.d.s"},
}

var rmNames = []string{"rne", "rtz", "rdn", "rup", "rmm"}

// isInt: the operation's result is an integer register's
func isInt(name string) bool {
	for _, p := range []string{"feq.", "flt.", "fle.", "fclass.", "fcvt.w.", "fcvt.wu.", "fcvt.l.", "fcvt.lu.", "fmv.x."} {
		if strings.HasPrefix(name, p) {
			return true
		}
	}
	return false
}

// asmText is the instruction of a loop: the destination ft3 (an integer result t4), the sources ft0, ft1, ft2 (an integer
// source t0), the rounding mode's name (or none)
func asmText(o op, rm string) string {
	d := "ft3"
	if isInt(o.name) {
		d = "t4"
	}
	src := []string{"ft0", "ft1", "ft2"}[:o.nargs]
	if o.intIn {
		src = []string{"t0"}
	}
	s := o.name + "\t" + d + ", " + strings.Join(src, ", ")
	if rm != "" {
		s += ", " + rm
	}
	return s
}

// program writes a self-checking program of the group's operations: for each operation and static rounding mode (and the
// dynamic mode, frm set from the vector) a loop over a table of vectors (a, b, c, result, flags, rm), fflags cleared before
// the instruction and read after it; the exit status 0, or the failing loop's number
func program(w *bufio.Writer, group string, seed uint64, stride int) {
	all := vectors(seed, 8)
	by := map[string][]vec{}
	for _, v := range all {
		by[v.op.name] = append(by[v.op.name], v)
	}
	opsByName := map[string]op{}
	for _, o := range ops() {
		opsByName[o.name] = o
	}
	fmt.Fprintf(w, "# rv64i's program (doc/asm/RISCV64-SURVEY.md, \"As built: RV7, floating point\"): %s, generated by\n", strings.Join(groups[group], ", "))
	fmt.Fprintf(w, "# test/asm/rv64i-fp/ref (fpref -asm %s -seed %d -stride %d) from its exact reference; each loop runs one instruction\n", group, seed, stride)
	fmt.Fprintf(w, "# over a table (a, b, c, result, fflags, rm as dwords; singles as the 64-bit registers that hold them), fflags\n")
	fmt.Fprintf(w, "# cleared before and read after it, frm set from the table for the dynamic mode; the exit status is 0, or the\n")
	fmt.Fprintf(w, "# number of the first loop whose vector differs.\n# exit: 0\n")
	fmt.Fprintf(w, "\t.text\n\t.globl\t_start\n_start:\n")
	type loop struct {
		o   op
		rm  string
		vs  []vec
		dyn bool
	}
	var loops []loop
	for _, name := range groups[group] {
		o := opsByName[name]
		vs := by[name]
		if !o.rm {
			var sel []vec
			for i, v := range vs {
				if i%stride == 0 || i >= len(vs)-8 {
					sel = append(sel, v)
				}
			}
			loops = append(loops, loop{o, "", sel, false})
			continue
		}
		var dyn []vec
		for k, rmn := range rmNames {
			var sel, mine []vec
			for _, v := range vs {
				if v.rm == uint32(k) {
					mine = append(mine, v)
				}
			}
			for i, v := range mine {
				if i%stride == 0 || i >= len(mine)-6 {
					sel = append(sel, v)
				}
				if i%(stride*3) == 1 {
					dyn = append(dyn, v)
				}
			}
			loops = append(loops, loop{o, rmn, sel, false})
		}
		loops = append(loops, loop{o, "dyn", dyn, true})
	}
	for i, l := range loops {
		n := i + 1
		fmt.Fprintf(w, "\t# loop %d: %s\n", n, strings.ReplaceAll(asmText(l.o, l.rm), "\t", " "))
		fmt.Fprintf(w, "\tla\ts0, .Lv%d\n\tli\ts1, %d\n\tli\ts4, %d\n.Ll%d:\n", n, len(l.vs), n, n)
		fmt.Fprintf(w, "\tld\tt0, 0(s0)\n\tld\tt1, 8(s0)\n\tld\tt2, 16(s0)\n")
		if l.dyn {
			fmt.Fprintf(w, "\tld\tt6, 40(s0)\n\tfsrm\tt6\n")
		}
		fmt.Fprintf(w, "\tfmv.d.x\tft0, t0\n\tfmv.d.x\tft1, t1\n\tfmv.d.x\tft2, t2\n\tfsflags\tzero\n")
		fmt.Fprintf(w, "\t%s\n\tfrflags\tt3\n", asmText(l.o, l.rm))
		if !isInt(l.o.name) {
			fmt.Fprintf(w, "\tfmv.x.d\tt4, ft3\n")
		}
		fmt.Fprintf(w, "\tld\tt5, 24(s0)\n\tbne\tt4, t5, .Lf%d\n\tld\tt5, 32(s0)\n\tbne\tt3, t5, .Lf%d\n", n, n)
		fmt.Fprintf(w, "\taddi\ts0, s0, 48\n\taddi\ts1, s1, -1\n\tbnez\ts1, .Ll%d\n\tj\t.Ln%d\n.Lf%d:\n\tj\tfail\n.Ln%d:\n", n, n, n, n)
	}
	fmt.Fprintf(w, "\tli\ta0, 0\n\tli\ta7, 93\n\tecall\nfail:\n\tmv\ta0, s4\n\tli\ta7, 93\n\tecall\n")
	fmt.Fprintf(w, "\n\t.data\n\t.p2align\t3\n")
	for i, l := range loops {
		fmt.Fprintf(w, ".Lv%d:\n", i+1)
		for _, v := range l.vs {
			fmt.Fprintf(w, "\t.dword\t0x%x, 0x%x, 0x%x, 0x%x, %d, %d\n", v.a, v.b, v.c, v.r, v.fl, v.rm)
		}
	}
}

func main() {
	seed := flag.Uint64("seed", 20261207, "the generator's seed")
	n := flag.Int("n", 400, "random vectors per operation and rounding mode")
	asm := flag.String("asm", "", "a group: its self-checking program (test/asm/rv64i/fp-GROUP.s) in place of the vectors")
	stride := flag.Int("stride", 12, "-asm: one vector in `stride` of each loop's (and the last few)")
	flag.Parse()
	w := bufio.NewWriter(os.Stdout)
	defer w.Flush()
	if *asm != "" {
		if _, ok := groups[*asm]; !ok {
			fmt.Fprintf(os.Stderr, "fpref: no group %s\n", *asm)
			os.Exit(2)
		}
		program(w, *asm, *seed, *stride)
		return
	}
	for _, v := range vectors(*seed, *n) {
		fmt.Fprintf(w, "%s %d %x %x %x %x %d\n", v.op.name, v.rm, v.a, v.b, v.c, v.r, v.fl)
	}
}
