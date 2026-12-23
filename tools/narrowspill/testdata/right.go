// Right code that resembles the faults: no hit, optimized or not (bin/narrowspill selftest). Each function is a hit
// when the part of the rule it names is taken out.
package main

type pair struct{ a, b, c, d, e uint32 }

var (
	s16  uint16
	s32  uint32
	g64  uint64
	g8   int8  = 'L'
	x16  int16 = -2
	sink uint32
)

//go:noinline
func call() {}

// a sign-extended byte held as 16 bits, compared with constants below the sign bit: equal or not, either way

//go:noinline
func constants() bool {
	c := uint16(g8)
	s16 = c
	call()
	return c == 'L' || c == '['
}

// a called function's narrow parameter: what is above its width is nobody's

//go:noinline
func narrow(op, r uint32) uint8 { return uint8(op>>8) | uint8(r)<<4 }

//go:noinline
func argument() uint8 {
	u := uint32(x16)
	s32 = u
	call()
	return narrow(0x100, u)
}

// 64-bit arithmetic on 32-bit values, stored in 32 bits

//go:noinline
func masked(op uint32) {
	u := uint32(x16)
	s32 = u
	call()
	sink = op | u<<10
}

// a narrow field of a structure in memory, stored from a wide register and loaded with its extension

//go:noinline
func field(p *uint64, i int) uint64 {
	v := *p
	var q [2]pair
	q[i&1].b = uint32(v)
	q[1].b++
	return uint64(q[0].b) + v
}

// an uint32 computed, spilled and widened: the reload is its extension

//go:noinline
func widened(a, b uint32) bool {
	u := a + b
	s32 = u
	call()
	return uint64(u) == g64
}

// a wide load and a narrow spill of the same register, the first on a path that never reaches the second

//go:noinline
func paths(p *uint64, q *uint32, k bool) (r uint64) {
	if k {
		return *p
	}
	v := *q
	s32 = v
	call()
	if uint64(v) == g64 {
		r = 1
	}
	return r
}

// narrow values that go round, spilled, reloaded and widened in one run of moves

//go:noinline
func round(p *[32]uint32, n int) (r uint64) {
	v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11 := p[0]*3, p[1]*3, p[2]*3, p[3]*3, p[4]*3, p[5]*3, p[6]*3, p[7]*3, p[8]*3, p[9]*3, p[10]*3, p[11]*3
	for i := 0; i < n; i++ {
		v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11 = v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v0+1
		r += uint64(v0)
	}
	return r + uint64(v0) + uint64(v1) + uint64(v2) + uint64(v3) + uint64(v4) + uint64(v5) + uint64(v6) + uint64(v7) + uint64(v8) + uint64(v9) + uint64(v10) + uint64(v11)
}

func main() {
	v := uint64(1<<40 + 5)
	w := uint32(7)
	println(constants(), argument(), field(&v, 0), widened(1, 2), paths(&v, &w, false), paths(&v, &w, true))
	var a [32]uint32
	println(round(&a, 5))
	masked(1)
	println(sink)
}
