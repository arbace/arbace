// The faults narrowspill looks for, one function each, as go1.27.1 compiles them: built optimized, the functions
// named split are hits on amd64, sign on arm64, shuffle12 and shuffled on amd64 and shuffle25 on arm64, and give a
// wrong answer; built with -N -l there is no hit and every answer is right (bin/narrowspill selftest). When the pinned
// toolchain no longer has the faults, the self-test fails for want of its hits.
package main

var (
	s8  uint8
	s16 uint16
	s32 uint32
	g16 uint16 = 0x101
	g32 uint32 = 0x10001
	g64 uint64 = 1<<32 + 1
)

//go:noinline
func call() {}

// split: the compare with memory is split, its load typed as the narrow operand

//go:noinline
func split32(p *uint32) bool {
	v := *p
	s32 = v
	c := uint64(v) == g64
	call()
	return c
}

//go:noinline
func split16(p *uint16) bool {
	v := *p
	s16 = v
	c := uint32(v) == g32
	call()
	return c
}

//go:noinline
func split8(p *uint8) bool {
	v := *p
	s8 = v
	c := uint16(v) == g16
	call()
	return c
}

// sign: a second sign extension dropped, the first one's register typed unsigned

//go:noinline
func sign16(x int8) int64 {
	u := uint16(x)
	s16 = u
	call()
	return int64(int16(u))
}

//go:noinline
func sign32(x int16) int64 {
	u := uint32(x)
	s32 = u
	call()
	return int64(int32(u))
}

//go:noinline
func wide(x int64) { println(x) }

//go:noinline
func signcall(x int8) { // the demand is the called function's
	u := uint16(x)
	s16 = u
	call()
	wide(int64(int16(u)))
}

// shuffle: more values than registers go round, one of them also wanted narrow

//go:noinline
func shuffle12(p *[32]uint64, n int) (r uint64) {
	v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11 := p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11]
	var t uint32
	for i := 0; i < n; i++ {
		v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, t = v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v0, uint32(v0)
	}
	return uint64(v0) + uint64(v1) + uint64(v2) + uint64(v3) + uint64(v4) + uint64(v5) + uint64(v6) + uint64(v7) + uint64(v8) + uint64(v9) + uint64(v10) + uint64(v11) + uint64(t)
}

//go:noinline
func shuffle25(p *[32]uint64, n int) (r uint64) {
	v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24 := p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15], p[16], p[17], p[18], p[19], p[20], p[21], p[22], p[23], p[24]
	var t uint32
	for i := 0; i < n; i++ {
		v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, t = v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, v0, uint32(v0)
	}
	return uint64(v0) + uint64(v1) + uint64(v2) + uint64(v3) + uint64(v4) + uint64(v5) + uint64(v6) + uint64(v7) + uint64(v8) + uint64(v9) + uint64(v10) + uint64(v11) + uint64(v12) + uint64(v13) + uint64(v14) + uint64(v15) + uint64(v16) + uint64(v17) + uint64(v18) + uint64(v19) + uint64(v20) + uint64(v21) + uint64(v22) + uint64(v23) + uint64(v24) + uint64(t)
}

// the same beside a variable whose address is taken: the slot is still a spill (a wrong answer on amd64)

//go:noinline
func shuffled(p *[32]uint64, n int) (r uint64) {
	v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24 := p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15], p[16], p[17], p[18], p[19], p[20], p[21], p[22], p[23], p[24]
	var t, x uint32
	call32(&x)
	for i := 0; i < n; i++ {
		v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, t = v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, v0, uint32(v0)
	}
	return uint64(v0) + uint64(v1) + uint64(v2) + uint64(v3) + uint64(v4) + uint64(v5) + uint64(v6) + uint64(v7) + uint64(v8) + uint64(v9) + uint64(v10) + uint64(v11) + uint64(v12) + uint64(v13) + uint64(v14) + uint64(v15) + uint64(v16) + uint64(v17) + uint64(v18) + uint64(v19) + uint64(v20) + uint64(v21) + uint64(v22) + uint64(v23) + uint64(v24) + uint64(t) + uint64(x)
}

//go:noinline
func call32(p *uint32) {}

//go:noinline
func shuffle25x16(p *[32]int32, n int) (r int64) {
	v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24 := p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15], p[16], p[17], p[18], p[19], p[20], p[21], p[22], p[23], p[24]
	var t uint16
	for i := 0; i < n; i++ {
		v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, t = v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, v0, uint16(v0)
	}
	return int64(v0) + int64(v1) + int64(v2) + int64(v3) + int64(v4) + int64(v5) + int64(v6) + int64(v7) + int64(v8) + int64(v9) + int64(v10) + int64(v11) + int64(v12) + int64(v13) + int64(v14) + int64(v15) + int64(v16) + int64(v17) + int64(v18) + int64(v19) + int64(v20) + int64(v21) + int64(v22) + int64(v23) + int64(v24) + int64(t)
}

func main() {
	b, h, w := uint8(1), uint16(1), uint32(1)
	println(split32(&w), split16(&h), split8(&b)) // false false false
	println(sign16(-1), sign32(-2))               // -1 -2
	signcall(-3)                                  // -3
	var a [32]uint64
	var c [32]int32
	for i := range a {
		a[i], c[i] = 1<<(32+i&31), -1
	}
	println(shuffle12(&a, 1)>>32, shuffle25(&a, 1)>>32) // 4095 33554431
	println(shuffled(&a, 1) >> 32)                      // 33554431
	println(shuffle25x16(&c, 1) - shuffle25x16(&c, 0))  // 65535
}
