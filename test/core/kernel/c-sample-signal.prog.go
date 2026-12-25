// A C program compiled by cf2g (arbace.c.cf2g) from its node program.
package main

import (
	"os"

	"math"

	"arbace/ci"
	"arbace/crt"
)

var _ = math.Pi

var _ = crt.Text

var P *ci.Prog

var M *crt.Mem

var F []*ci.Func

var G []int64

var WTq80 = crt.WType{N: 80, Signed: false, Float: true}

var WTs128 = crt.WType{N: 128, Signed: true}

var WC0 = ci.MustWide(WTq80, "0x3ffe8000000000000000")

var D0 = `(static 1 5 1 1 "[0 \"greeting\"]")
(static 2 4 4 0 "[0 \"counter\"]")
(static 3 16 16 0 "[0 \"half\"]")
(static 4 6 1 1)
(data 4 0 "636f726500")
(fn 0 "twice")
`

var D1 = `(fn 1 "main")
(fn 2 "signal")
(fn 3 "sum")
`

var D2 = `(entry 1)
`

var CC0 = &ci.Code{FrameSize: 0, Variadic: false, Params: []ci.Param{ci.Param{K: 'i', Slot: 0}}}

func cf0(t *ci.Thread, args []ci.Arg) ci.Arg {
	fr, sp := ci.Enter(t, F[0], CC0, args)
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = base
	_ = vaa
	var i0 int64
	if len(args) > 0 {
		i0 = args[0].I
	}
	i0 = int64(int32(i0))
	ret = ci.Arg{K: 'i', I: int64(int32(i0 * 2))}
	goto Lret
Lret:
	;
	ci.Leave(t, fr, sp)
	return ret
}

var CC1 = &ci.Code{FrameSize: 64, Variadic: false, Params: []ci.Param{}}

func cf1(t *ci.Thread, args []ci.Arg) ci.Arg {
	fr, sp := ci.Enter(t, F[1], CC1, args)
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = base
	_ = vaa
	var i0 int64
	var i1 int64
	var i2 int64
	var i4 int64
	var i5 int64
	var i6 int64
	var i7 int64
	var i8 int64
	var i9 int64
	var i10 int64
	var i11 int64
	var i12 int64
	var i13 int64
	var i14 int64
	var i15 int64
	var i16 int64
	var i17 int64
	var i18 int64
	var i19 int64
	var t1 int64
	var t2 int64
	var t3 int64
	var t4 int64
	var w5 crt.Wide
	var w6 crt.Wide
	var t7 int64
	var t8 int64
	var t12 int64
	var t13 int64
	var t14 int64
	var t15 int64
	var t16 int64
	var t18 int64
	var t19 int64
	var t20 int64
	var t21 int64
	var t22 int64
	var t23 int64
	var t24 int64
	ci.VlaMarkAt(t, &i6, i7)
	i0 = 4194304
	t1 = base + 0
	M.Fill(uint64(t1), 0, 16)
	t2 = i0
	t3 = P.CallAddr(t, uint64(t2), []ci.Arg{{K: 'i', I: 3}}).I
	t4 = cf2(t, []ci.Arg{{K: 'i', I: base + 16}, {K: 'i', I: int64(int32(t3))}}).I
	M.Move(uint64(base+0), uint64(t4), 16)
	w5 = WTs128.Norm(WTs128.Shl(crt.WFromInt64(WTs128, int64(int32(M.Load32(uint64(base+0+ci.K(1)*0))))), uint64(ci.K(70))))
	M.StoreWide(uint64(base+32), WTs128, w5)
	w6 = WTq80.Norm(WTq80.Mul(M.LoadWide(uint64(G[3]), WTq80), crt.WFromFloat64(WTq80, M.LoadF64(uint64(base+0+ci.K(1)*8)))))
	M.StoreWide(uint64(base+48), WTq80, w6)
	i1 = 3
	i4 = i1
	i5 = i4 * 4
	t7 = i5
	_ = t7
	t8 = ci.VlaAllocAt(t, &i8, &i9, &i7, t7)
	i2 = t8
	i10 = 0
	if !(i10 < i1) {
		goto G11
	}
G9:
	;
	t13 = i2 + i10*4
	if ci.Bool(i10) != 0 && ci.BitLoad(M, "u32", uint64(base+0+ci.K(1)*4), 0, 3, false) != 0 {
		t12 = i10
	} else {
		t12 = int64(int32(-i10))
	}
	t14 = int64(int32(t12))
	M.Store32(uint64(t13), uint32(t14))
	t15 = t15 + 1
	if t15 >= 1024 {
		t15 = 0
		ci.BackEdge(t)
	}
	i11 = i10
	i10 = int64(int32(i11 + 1))
	_ = i11
	if !(i10 < i1) {
		goto G11
	}
	goto G9
G11:
	;
	t16 = int64(int32(M.Load32(uint64(i2 + ci.K(2)*4))))
	switch t16 {
	case 2:
		goto L16
	}
	if t16 >= 3 && t16 <= 5 {
		goto L17
	}
	goto L18
L16:
	;
	i12 = 1
	i13 = G[2]
	t18 = int64(int32(int64(int32(int64(int32(M.Load32(uint64(i13)))) + i12))))
	M.Store32(uint64(i13), uint32(t18))
L17:
	;
	i14 = 2
	i15 = G[2]
	t19 = int64(int32(int64(int32(int64(int32(M.Load32(uint64(i15)))) + i14))))
	M.Store32(uint64(i15), uint32(t19))
	goto G17
L18:
	;
	goto L19
G17:
	;
	t20 = cf3(t, []ci.Arg{{K: 'i', I: 3}, {K: 'i', I: 1}, {K: 'i', I: 2}, {K: 'i', I: 3}}).I
	i17 = t20
	if i17 > 5 {
		t21 = i17
	} else {
		t21 = 0
	}
	i16 = t21
	i18 = i16
	i19 = G[2]
	t22 = int64(int32(int64(int32(int64(int32(M.Load32(uint64(i19)))) + i18))))
	M.Store32(uint64(i19), uint32(t22))
L19:
	;
	t24 = int64(int32(int64(int32(int64(int32(int64(int32(int64(WTs128.Uint64(WTs128.Shr(M.LoadWide(uint64(base+32), WTs128), uint64(ci.K(70)))))))+ci.X87Fix("i32", WTq80, M.LoadWide(uint64(base+48), WTq80))))+int64(int32(M.Load32(uint64(G[2])))))) + ci.B(int64(int32(int64(int8(M.Load8(uint64(G[1]+ci.K(1)*1)))))) == 111)))
	t23 = int64(int32(ci.BitLoad(M, "u32", uint64(base+0+ci.K(1)*4), 0, 3, false)))
	if t23 == 0 {
		t23 = 1
	}
	ret = ci.Arg{K: 'i', I: int64(int32(t24 - t23))}
	goto Lret
	if i6 != 0 {
		t.SP = uint64(i6)
	}
	ret = ci.Arg{K: 'i', I: 0}
	goto Lret
Lret:
	;
	ci.Leave(t, fr, sp)
	return ret
}

var CC2 = &ci.Code{FrameSize: 16, Variadic: false, Params: []ci.Param{ci.Param{K: 'i', Slot: 0}, ci.Param{K: 'i', Slot: 1}}}

func cf2(t *ci.Thread, args []ci.Arg) ci.Arg {
	fr, sp := ci.Enter(t, F[2], CC2, args)
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = base
	_ = vaa
	var i0 int64
	var i1 int64
	var t1 int64
	var t2 int64
	var u4 float64
	var t5 int64
	if len(args) > 0 {
		i0 = args[0].I
	}
	if len(args) > 1 {
		i1 = args[1].I
	}
	t1 = base + 0
	M.Fill(uint64(t1), 0, 16)
	t2 = int64(int32(i1))
	M.Store32(uint64(base+0), uint32(t2))
	_ = ci.BitStore(M, "u32", uint64(base+0+ci.K(1)*4), int64(uint32(ci.K(5))), 0, 3, false)
	u4 = float64(crt.FDiv(float64(i1), math.Float64frombits(4616189618054758400)))
	M.StoreF64(uint64(base+0+ci.K(1)*8), u4)
	t5 = base + 0
	M.Move(uint64(i0), uint64(t5), 16)
	ret = ci.Arg{K: 'i', I: i0}
	goto Lret
Lret:
	;
	ci.Leave(t, fr, sp)
	return ret
}

var CC3 = &ci.Code{FrameSize: 24, Variadic: true, Params: []ci.Param{ci.Param{K: 'i', Slot: 0}}}

func cf3(t *ci.Thread, args []ci.Arg) ci.Arg {
	fr, sp := ci.Enter(t, F[3], CC3, args)
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = base
	_ = vaa
	var i0 int64
	var i1 int64
	var i2 int64
	var i3 int64
	var i4 int64
	var t1 int64
	var t5 int64
	var t6 int64
	if len(args) > 0 {
		i0 = args[0].I
	}
	t1 = 755914244144
	M.Store64(uint64(base+0), uint64(t1))
	M.Store64(uint64(base+0+ci.K(8)*1), uint64(vaa))
	i1 = 0
	i2 = 0
	if !(i2 < i0) {
		goto G4
	}
G2:
	;
	t5 = ci.VaArgAt(M, base+0+ci.K(8)*1, 8)
	i4 = int64(int32(M.Load32(uint64(t5))))
	i1 = int64(int32(i1 + i4))
	t6 = t6 + 1
	if t6 >= 1024 {
		t6 = 0
		ci.BackEdge(t)
	}
	i3 = i2
	i2 = int64(int32(i3 + 1))
	_ = i3
	if !(i2 < i0) {
		goto G4
	}
	goto G2
G4:
	;
	ret = ci.Arg{K: 'i', I: i1}
	goto Lret
Lret:
	;
	ci.Leave(t, fr, sp)
	return ret
}

func in0(fr *ci.Frame) ci.Ctl {
	t := fr.T
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = t
	_ = base
	_ = vaa
	_ = ret
	M.Move(uint64(G[1]), uint64(G[4]), 5)
	return ci.CNext
}

func in1(fr *ci.Frame) ci.Ctl {
	t := fr.T
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = t
	_ = base
	_ = vaa
	_ = ret
	var t1 int64
	t1 = int64(int32(ci.K(7)))
	M.Store32(uint64(G[2]), uint32(t1))
	return ci.CNext
}

func in2(fr *ci.Frame) ci.Ctl {
	t := fr.T
	base := int64(fr.Base)
	vaa := int64(fr.VA)
	var ret ci.Arg
	_ = t
	_ = base
	_ = vaa
	_ = ret
	var w1 crt.Wide
	w1 = WTq80.Norm(WC0)
	M.StoreWide(uint64(G[3]), WTq80, w1)
	return ci.CNext
}

func Main(args []string) {
	ci.AotMain(args, func(p *ci.Prog, l *ci.Loader) {
		P = p
		M = p.M
		l.TopText(D0)
		l.SetCompiled(0, cf0)
		l.TopText(D1)
		l.SetCompiled(1, cf1)
		l.SetCompiled(2, cf2)
		l.SetCompiled(3, cf3)
		p.Inits = append(p.Inits, ci.Init{S: ci.GoStmt(in0)})
		p.Inits = append(p.Inits, ci.Init{S: ci.GoStmt(in1)})
		p.Inits = append(p.Inits, ci.Init{S: ci.GoStmt(in2)})
		l.TopText(D2)
		F = p.Funcs
		G = p.StaticsI()
	})
}

func main() {
	Main(os.Args[1:])
}
