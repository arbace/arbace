package main

import (
	"encoding/binary"
	"fmt"
	"math"

	"arbace/ci"
	"arbace/corebound"
	"arbace/crt"
	"arbace/oi"
	"arbace/py"
	"arbace/scm"
)

// An array given to C (OF-9): the items of the caller's list copied into memory that is C's until the call returns, then freed. Behind a
// pointer to const (K "array") nothing comes back; behind one C may write through (K "inout"), each item C changed is written into the
// caller's own list as the call returns, so that list must be one that can change. The copy is a mapping of its own of the items' bytes and
// no more (PinCall), so C's first step past either end is a crash that is told as one, never another value read.

// fixed is what stands beside a list that can't change where C changes one: its language's one that can.
func fixed(v any) string {
	if _, ok := v.(py.Object); ok {
		return ", which can't change (a list can),"
	}
	if _, ok := v.(*scm.Vector); ok {
		return ", which is a constant (one that vector or make-vector makes can change),"
	}
	return ", which can't change in place (a vector can),"
}

func isArray(t *corebound.Itype) bool { return t.K == "array" || t.K == "inout" }

// itemSize is the bytes of a C item of the type t.
func itemSize(t *corebound.Itype) int {
	switch {
	case t.K == "int":
		return t.Bits / 8
	case t.Text == "f32":
		return 4
	}
	return 8
}

// put writes the crossed value x as a C item of the type t.
func put(b []byte, t *corebound.Itype, x any) {
	var n uint64
	switch y := x.(type) {
	case int64:
		n = uint64(y)
	case uint64:
		n = y
	case float64:
		n = math.Float64bits(y)
		if t.Text == "f32" {
			n = uint64(math.Float32bits(float32(y)))
		}
	}
	for i := range b {
		b[i] = byte(n >> (8 * i))
	}
}

// get is the C item of the type t at b as a crossed value.
func get(b []byte, t *corebound.Itype) any {
	var w [8]byte
	copy(w[:], b)
	n := binary.LittleEndian.Uint64(w[:])
	switch {
	case t.K == "u64":
		return n
	case t.Text == "f32":
		return float64(math.Float32frombits(uint32(n)))
	case t.K == "float":
		return math.Float64frombits(n)
	}
	return corebound.LiftInt(int64(n), t.Bits, t.Signed)
}

// arrayItems is the items of v, a language's list or array, and set, which writes one of them back: nil for a list that can't change.
func arrayItems(v any) (xs []any, set func(i int, x any), ok bool) {
	switch a := v.(type) {
	case *py.List:
		xs, _ = members(v)
		return xs, func(i int, x any) {
			if i < len(a.Items) {
				a.Items[i] = x.(py.Object)
			}
		}, true
	case *py.Tuple:
		for _, x := range a.Items {
			xs = append(xs, x)
		}
		return xs, nil, true
	case *scm.Vector:
		if a.RO {
			return a.V, nil, true
		}
		return append([]any{}, a.V...), func(i int, x any) { a.V[i] = x }, true
	case *oi.FloatArray:
		for _, x := range a.F {
			xs = append(xs, x)
		}
		return xs, func(i int, x any) { a.F[i] = x.(float64) }, true
	case *oi.Block:
		if a.Tag == 0 {
			for _, x := range a.F {
				xs = append(xs, x)
			}
			return xs, func(i int, x any) { a.F[i] = x }, true
		}
	}
	xs, ok = members(v)
	return xs, nil, ok
}

// lowerArray is the list v, argument arg, copied into C's memory at the type t: its address, and what writes back what C changed (nil: nothing to).
func (c *cWorld) lowerArray(op string, from corebound.Managed, t *corebound.Itype, arg int, v any) (any, func()) {
	e, n := t.A[0], itemSize(t.A[0])
	xs, set, ok := arrayItems(v)
	if !ok {
		corebound.Wrong(op, "no list")
	}
	if t.K == "inout" && set == nil {
		corebound.Wrong(op, "a list that can't change")
	}
	b := make([]byte, n*len(xs))
	for i, x := range xs {
		put(b[i*n:(i+1)*n], e, from.Lift(op, e, fraction(e, x)))
	}
	was := string(b)
	p := c.w.PinCall(op, b)
	if len(b) == 0 {
		p++ // a mapping has one byte at least; no item stands at this address
	}
	given = append(given, givenArray{p, uint64(len(b)), arg, describe(v)})
	a := ci.Arg{K: 'i', I: int64(p)}
	if t.K == "array" {
		return a, nil
	}
	return a, func() {
		for i := range xs {
			if y := b[i*n : (i+1)*n]; string(y) != was[i*n:(i+1)*n] {
				set(i, from.Lower(op, e, get(y, e)))
			}
		}
	}
}

// givenArray is an array C has for the call in flight: its place and size there, the argument it is (from 0) and what it is in words.
type givenArray struct {
	at, size uint64
	arg      int
	says     string
}

var given []givenArray

// overrun is what C did at the address a when it stands just outside an array given to it, else "".
func overrun(a uint64) string {
	for _, g := range given {
		if a >= g.at+g.size && a < g.at+g.size+crt.PageSize || a < g.at && a+crt.PageSize >= g.at {
			end := "end"
			if a < g.at {
				end = "start"
			}
			return fmt.Sprintf("it went past the %s of argument %d, %s", end, g.arg+1, g.says)
		}
	}
	return ""
}
