package main

import (
	"errors"
	"fmt"
	"math"
	"os"
	"runtime"
	"strconv"
	"strings"
	"sync"
)

// run: program seed under try, unless the argument names it or a later one (the judge goes on past a program that ended the run)
func run(seed int, f func()) {
	if len(os.Args) > 1 {
		if from, _ := strconv.Atoi(os.Args[1]); seed <= from {
			return
		}
	}
	try(strconv.Itoa(seed), f)
}

var _ = errors.New
var _ = math.Pi
var _ runtime.Error
var _ = strings.Repeat
var _ sync.Mutex

type integer interface {
	~int8 | ~int16 | ~int32 | ~int64 | ~int | ~uint8 | ~uint16 | ~uint32 | ~uint64 | ~uint | ~uintptr
}
type ordered interface {
	integer | ~float32 | ~float64 | ~string
}

func out(tag string, a ...any) {
	fmt.Print(tag)
	for _, x := range a {
		if s, ok := x.(string); ok {
			fmt.Printf(" %q", s)
		} else {
			fmt.Printf(" %v", x)
		}
	}
	fmt.Println()
}

func tr[T any](tag string, x T) T {
	out(tag, x)
	return x
}

func id[T any](x T) T { return x }

func at[S ~[]E, E any](s S, i uint) (e E) {
	if len(s) > 0 {
		e = s[i%uint(len(s))]
	}
	return
}

func f2i(x float64) int {
	if x > -100000 && x < 100000 {
		return int(x)
	}
	return -7
}

func clip[S ~[]E, E any](s S) S { return s[:len(s):len(s)] }

func cut(s string) string {
	if len(s) > 24 {
		return s[:24]
	}
	return s
}

func try(tag string, f func()) {
	defer func() {
		if r := recover(); r != nil {
			_, re := r.(runtime.Error)
			out(tag+" panic", re, fmt.Sprint(r))
		}
	}()
	f()
	out(tag + " done")
}

func seq(tag string, n int) func(func(int) bool) {
	return func(yield func(int) bool) {
		defer out(tag + " end")
		for i := 0; i < n; i++ {
			if !yield(i) {
				out(tag+" stop", i)
				return
			}
		}
	}
}

func seq2[T any](xs ...T) func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		for i, x := range xs {
			if !yield(i, x) {
				return
			}
		}
	}
}

func ptrto[T any](x T) *T { return &x }

// program 22
type p22_T1 struct {
	F0 int8
	F1 int
	F2 int
}

type p22_T2 struct {
	F0 uint32
	F1 p22_T1
	F2 int16
}

type p22_T3 struct {
	F0 [2]int
	F1 p22_T1
	F2 p22_T2
}

func p22_f4(a5 string, a6 float32, a7 int) uint16 {
a6 = float32(id[uintptr](uintptr(0b1)))
return (id[uint16](uint16(65534)) & uint16(0b10) ^ id[uint16](uint16(1)) * uint16(0))
}

func p22_f8() p22_T3 {
return (p22_T3{F1: (p22_T1{F2: int(9223372036854775807), F0: int8(-128)}), F2: (p22_T2{uint32(0x0), (p22_T1{F2: int(-9223372036854775808)}), int16(0b10)})})
}

func p22_f9() uint {
L11:
for v10 := range 0 {
_ = v10
v10 = v10
v10 <<= max(id[uint8](uint8(1)) << (id[int32](int32(0x7ffffffe)) & 63), uint8(1<<(id[uint](uint(18446744073709551614))&7)))
if false {
if uint(id[uint](uint(24))) >= id[uint](uint(18446744073709551614)) - uint(0) {
var v10 bool = !func() bool { if (any(p22_T2((p22_T2{uint32(0o1), (p22_T1{F2: v10, F1: v10}), int16(32766)})))) == (any(int(v10))) { return true && false }; return false }()
_ = v10
v10 = (func() [3]string { if v10 { return ([3]string{2: "\t"}) }; return ([3]string{"", "世\U0001F600\U0001F600é", "\x00"}) }()) != (([3]string{string(func(s13 string, n uint) string { return s13[n%uint(len(s13)+1):] }("xyz\x00\U0001F600", id[uint](uint(2)))), func() string { if v10 { return "" }; return "a" }(), func() string { if v10 { return "\xed\xa0\x800é" }; return "\xe4\xb8" }()}))
if (v10 || (v10 || v10)) {
break L11
}
} else if (((p22_T3{F2: (p22_T2{F0: uint32(3)}), F0: ([2]int{})})) == ((p22_T3{F0: ([2]int{v10, v10}), F1: (p22_T1{F0: int8(-98)})}))) {
v10--
var v14 p22_T2
_ = v14
} else {
if ((any(string(" "))) == (any(nil))) {
break L11
}
}
} else if (id[string]("") > "bcé\xc3" && [...]bool{true, true}[uint(v10)%2]) {
g15 := 0
_ = g15
L16:
g15++
{
v10 = -(func() int { if true { return v10 }; return v10 }() << (any(uint(uint(18446744073709551614))).(uint) & 71))
}
if g15 < 1 {
goto L16
}
v10 := (p22_T1{F1: id[int](int(0)) % (v10 | 1) >> (int16(len(id[string]("\"\t"))) & 127), F0: int8(f2i(float64(id[float64](float64(16777217)) + float64(-2.25)))), F2: (func() int { if false { return v10 }; return v10 }() - (v10 + v10))})
_ = v10
_ = v10
}
}
return max(id[uint](uint(18446744073709551614)), uint('4'), uint(id[int32](int32(2)))) & uint(id[int](int(9223372036854775807)))
}

func p22_f18(a19 []uint64) bool {
type T20 struct {
A uint32
B uint64
C struct{ D, E int8 }
}
l21 := T20{A: id[uint32](uint32(3)) & uint32(2), B: id[uint64](uint64(0o126)) % (id[uint64](uint64(0x2)) | 1)}
_ = l21
l22 := l21
_ = l22
l22.C.D, l22.C.E = 5, l22.C.D
out("22.1", l21 == l22, l21, l22, fmt.Sprintf("%T %+v", l21, l22))
l21n := struct{ A uint32; B []uint64 }{id[uint32](uint32(3)) << 3, []uint64{uint64(1<<(id[uint](uint(8231467553984048940))&63))}}
_ = l21n
out("22.2", l21n)
l22p := [...]*T20{&l21, {}, nil}
_ = l22p
l22p[0].C.E = 9
out("22.3", l21.C, *l22p[1] == T20{}, l22p[2] == nil)
l22m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l22m
out("22.4", l22m)
s23 := string(cut(string(string(func(s25 string, n uint) string { return s25[n%uint(len(s25)+1):] }("\u00e9\"a", id[uint](uint(0b0)))) + "\"\xe4\xb8\U0001F600")))
_ = s23
b24 := []byte(s23)
_ = b24
for i := range b24 { b24[i] ^= 134 }
out("22.5", s23, string(b24), len([]rune(string(b24))), []rune(s23), string(b24) < s23)
for i, c := range string(b24) {
out("22.6", i, c, string(c), string(b24)[i])
}
var sb26 strings.Builder
for i := 3; i > 0; i-- { fmt.Fprintf(&sb26, "%d,", i) }
out("22.7", sb26.String())
return id[int](int(-9223372036854775808)) + int(25) != id[int](int(0b11111)) % 16
}

var p22_G27 any = any(string("xyz"))

func p22_g32[S ~[]E, E, R any](s S, f func(int, E) R, keep func(R) bool) (r []R, n int) {
	for i, e := range s {
		if x := f(i, e); keep == nil || keep(x) {
			r = append(r, x)
		} else {
			n++
		}
	}
	return
}

func p22_main() {
type T28 struct {
A uint8
B p22_T2
C struct{ D, E int8 }
}
l29 := T28{A: tr("22.8", id[uint8](uint8(254))), B: (p22_T2{uint32(4294967295), (p22_T1{F2: int(0x7ffffffffffffffe), F1: int(3)}), int16(24869)})}
_ = l29
l30 := l29
_ = l30
l30.C.D, l30.C.E = 5, l30.C.D
out("22.9", l29 == l30, l29, l30, fmt.Sprintf("%T %+v", l29, l30))
l29n := struct{ A uint8; B []p22_T2 }{uint8(0o2), []p22_T2{(p22_T2{uint32(0o26424627460), (p22_T1{int8(0), int(68), int(-38)}), int16(0b0)})}}
_ = l29n
out("22.10", l29n)
l30p := [...]*T28{&l29, {}, nil}
_ = l30p
l30p[0].C.E = 9
out("22.11", l29.C, *l30p[1] == T28{}, l30p[2] == nil)
l30m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l30m
out("22.12", l30m)
out("22.13", min(string(cut(fmt.Sprint(float64(0x1.8p1)))), string(cut(string((id[string]("aébc") + "")))), string(cut(fmt.Sprint(""))), string(cut(string((id[string]("\x00\xe4\xb8") + "\xc3\x00"))))), max(string(cut(fmt.Sprint(float64(0x1.8p1)))), string(cut(string((id[string]("aébc") + "")))), string(cut(fmt.Sprint(""))), string(cut(string((id[string]("\x00\xe4\xb8") + "\xc3\x00"))))))
z31 := complex(float64(-2), float64(0))
_ = z31
z31 = z31*z31 + 2 - 3i
out("22.14", z31, real(z31), imag(z31), z31 == z31, -z31)
try("22.17", func() {
for i := range func(y func(int) bool) { defer func() { out("22.15", fmt.Sprint(recover())) }(); y(1); y(2) } {
if i == 9 { panic("body") }
out("22.16", i)
}
})
r33, n34 := p22_g32([]int{int(id[int8](int8(3))), int(1<<(id[uint](uint(3))&63)), id[int](int(1)) &^ int(-60)}, func(i int, e int) float64 { return float64(float64(id[float64](float64(3)) * float64(-7.75)) + float64(id[float64](float64(1.0000001)) * float64(1))) }, nil)
_, _ = r33, n34
out("22.18", r33, n34, len(r33))
out("22.19", p22_G27)
var v35 []int64
_ = v35
for v36, v37 := range seq2[bool]() {
_, _ = v36, v37
if (((p22_T1{F1: v36})) == (any(p22_T1((p22_T1{F0: int8(127), F1: int(-5100274138513777189), F2: v36}))).(p22_T1))) {
break
}
}
for v39 := range uint8(4) {
_ = v39
p22_G27 = any(([3]uint8)(func() [3]uint8 { if id[int64](int64(-9223372036854775808)) > int64(-9223372036854775808) { return ([3]uint8{v39, uint8(0)}) }; return ([3]uint8{v39, v39}) }()))
f41 := func() int {
for v42, v43 := range string(rune(-1)) {
out("22.20", v42, v43)
v35 = ([]int64{id[int64](int64(-9223372036854775808)) >> (at(v35, ^id[uint](uint(12696614505831788360))) & 7), id[int64](int64(3)) % 9223372036854775807 - int64(id[int8](int8(127))), int64(len(string(cut(string(id[string]("\"  \x00") + "")))))})
v43 = v43
}
return int([...]uint{uint(3), uint(2)}[v39%2])
}
v45 := f41()
_ = v45
_ = v45
out("22.21", v45)
v46 := p22_f18(([]uint64{}))
_ = v46
_ = v46
out("22.22", v46)
}
out("22.23", v35, p22_G27)
v35 = ([]int64{^id[int64](int64(0b111111111111111111111111111111111111111111111111111111111111111))})
var v47 *int64 = ptrto(int64((id[int64](int64(-84)) | int64(-8438260092538524726)) &^ (id[int64](int64('5')) / 10)))
_ = v47
out("22.24", v35, p22_G27)
out("22.25", v35, p22_G27)
}

// program 28
type p28_T1 struct {
	F0 [4]uint
}

func p28_f2(a3 p28_T1, a4 bool) p28_T1 {
a3.F0 = a3.F0
v5 := uint32(id[uint32](uint32(0x1)) << 7 << (id[uint16](uint16(0o104660)) >> (id[int16](int16(-10804)) & 127) & 71) | (-id[uint32](uint32(0)) ^ (id[uint32](uint32(0o37777777776)) | uint32(3049830090))))
_ = v5
_ = v5
v6 := a3
_ = v6
_ = v6
v6, a3 = a3, v6
return (p28_T1{F0: ([4]uint{a3.F0[2], a3.F0[1], a3.F0[v5%4]})})
}

func p28_f7(a8 int, a9 uint) p28_T1 {
a8 = (int(len(string(rune(id[int32](int32(2147483646)))))) - a8)
v10 := string("")
_ = v10
_ = v10
a8 = a8
for v11, v12 := range string(rune(id[int32](int32(2147483647)) & int32(3))) {
_, _ = v11, v12
for v14 := uint8(0); v14 < 3; v14++ {
v16 := int32(int32(1<<(-a9&63)))
_ = v16
_ = v16
}
}
return (p28_T1{([4]uint{a9, a9, a9})})
}

func p28_f17(a18 string, a19 [2]int16, a20 uint32) (r21 p28_T1) {
if ((r21) == ((p28_T1{r21.F0}))) {
var v22 int32
_ = v22
for _, v24 := range a19 {
_ = v24
w26 := 0
_ = w26
for w26 < 2 {
w26++
a18, a18 = a18, string([]rune(id[string]("\x00 0\"")))
r21.F0, a20 = ([4]uint{r21.F0[3], r21.F0[2] << 3}), a20 % 9
}
}
}
if v28 := uintptr(id[uintptr](uintptr(0)) * uintptr(0) << (id[int8](int8(0)) & 127)); v28 == v28 && (false) {
v29 := func() bool { if v28 == uintptr(0) { return (any(p28_T1(r21))) != (any(string(a18))) }; return func() bool { if false { return true }; return true }() }() || ([...]bool{true, true, false}[v28%3] || id[float32](float32(1e10)) < float32(0.1))
_ = v29
_ = v29
}
r21.F0 = ([4]uint{r21.F0[a20%4]})
return
}

type p28_M37 int8

func (m p28_M37) Val(x int8) p28_M37 { return p28_M37(+id[int8](int8(0b100011))) }

func (m *p28_M37) Inc() *p28_M37 {
	*m += 3
	return m
}

func (m *p28_M37) Do(x int8) { v := *m; { m := v; _ = m; *(&v) = p28_M37(int8(id[uint64](uint64(2)) + uint64(18446744073709551615))) }; *m = v }

func (m p28_M37) String() string { return fmt.Sprintf("<%d>", int8(m)) }

func p28_f30()  {
for v31 := range 0 {
_ = v31
var v33 p28_T1
_ = v33
s34 := []uint{v33.F0[uint(v31)%4] | v33.F0[1], v33.F0[uint(v31)%4], uint(18446744073709551615) + v33.F0[2], v33.F0[uint(v31)%4], v33.F0[uint(v31)%4]}
_ = s34
s35 := s34[2:3]
_ = s35
out("28.1", s35, len(s35), cap(s35))
s35 = clip(append(clip(s35), s34...))
out("28.2", s34, s35, len(s35), cap(s35))
s36 := append([]uint(nil), s35...)
_ = s36
_ = s36
}
m38 := p28_M37(id[int8](int8(0)) - int8(-124))
_ = m38
g39, h40 := m38.Val, m38.Inc
_, _ = g39, h40
var i41 any = m38
m38.Inc().Inc()
h40()
m38.Do(tr("28.3", id[int8](int8(0x1))))
out("28.4", m38, g39(2), i41, i41 == any(m38), i41.(p28_M37).Val(1))
out("28.5", (*p28_M37).Inc(&m38) == &m38)
out("28.6", m38)
for _, f := range []func(int8) p28_M37{m38.Val, i41.(p28_M37).Val} {
m38++
out("28.7", f(1))
}
{
defer func(f func(int8) p28_M37) { out("28.8", f(1)) }(m38.Val)
m38--
}
x43 := uintptr(id[uintptr](uintptr(18446744073709551615)) % (id[uintptr](uintptr(59)) | 1))
_ = x43
for _, n := range []int32{0, 1, 7, 8, 31, 32, 63, 64, 65} {
out("28.9", x43<<n, x43>>n, uintptr(1)<<n - 1, ^x43>>n)
}
try("28.11", func() {
n := int64((id[int](int(9223372036854775806))) % 9)
_ = n
out("28.10", int32(id[uint64](uint64(57))) >> n)
})
}

var p28_G44 uint64 = id[uint64](uint64(0)) / 1 ^ uint64(id[uint16](uint16(3)))

var p28_G45 p28_T1 = (p28_T1{F0: ([4]uint{uint(0x3), uint(18446744073709551614)})})

func p28_va48(k int, xs ...string) (int, bool, []string) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p28_va63(k int, xs ...p28_T1) (int, bool, []p28_T1) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p28_va71(k int, xs ...[4]bool) (int, bool, [][4]bool) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p28_main() {
out("28.12", min([...]float64{float64(0.5), float64(1.0000001), float64(0.5)}[p28_G44%3]), max([...]float64{float64(0.5), float64(1.0000001), float64(0.5)}[p28_G44%3]))
z46 := complex(float32(1), float32(5))
_ = z46
z46 = z46*z46 + 8 - 3i
out("28.13", z46, real(z46), imag(z46), z46 == z46, -z46)
out("28.14", p28_G44, p28_G45)
const k47 = ((-('~' / 0x1p-3)) / (1e10 + '9'))
out("28.15", float32(k47), float64(k47), complex64(complex(k47, 1)), complex64(k47 + 2i))
if ((any(nil)) != (any(uint(p28_G45.F0[2])))) {
p28_G45 = p28_G45
}
s49 := []string{string(cut(string(id[string]("\U0001F600\u00e9\xed\xa0\x80") + "\t\U0001F600"))), func() string { if true { return "" }; return "xyz\xe4\xb8\U0001F600" }()}
_ = s49
a50, b51, c52 := p28_va48(1, s49...)
_, _, _ = a50, b51, c52
out("28.16", a50, b51, c52, s49)
a50, b51, _ = p28_va48(1)
out("28.17", a50, b51)
a50, b51, c52 = p28_va48(0, string(func(s53 string, n uint) string { return s53[n%uint(len(s53)+1):] }("\U0001F600世xyz世", p28_G45.F0[3])))
out("28.18", a50, b51, c52)
out(fmt.Sprint(p28_va48(1, nil...)))
p28_G45, p28_G45.F0[0] = tr("28.19", (p28_T1{F0: p28_G45.F0})), uint(id[int64](int64(0x7fffffffffffffff)))
out("28.20", p28_G44, p28_G45)
m54 := map[float32]int{}
_ = m54
n55 := float32(math.NaN())
_ = n55
m54[n55] = 1
m54[n55] = 2
m54[0] = id[int](int(0b0)) + int(0o1)
m54[float32(math.Copysign(0, -1))]++
delete(m54, n55)
n56 := 0
_ = n56
for k, v := range m54 {
if k != k {
n56 += v
}
}
_, o57 := m54[n55]
_, _ = 0, o57
out("28.21", len(m54), n56, o57, m54[0])
clear(m54)
out("28.22", len(m54))
a58 := [2]float32{n55, 1}
_ = a58
out("28.23", a58 == a58, any(a58) == any(a58), min(n55, 1), max(1, n55))
out("28.24", p28_G44, p28_G45)
s59 := []int32{id[int32](int32(2147483647)) / 2147483647, (id[int32](int32(3)) &^ int32(-49)), tr("28.25", id[int32](int32(2147483647))), (id[int32](int32(1493063563)) * int32(-10)), int32(1<<(p28_G45.F0[1]&7))}
_ = s59
s60 := s59[3:4]
_ = s60
out("28.26", s60, len(s60), cap(s60))
out("28.27", copy(s59[2:], s59[0:]))
out("28.28", s59, s60, len(s60), cap(s60))
s61 := append([]int32(nil), s60...)
_ = s61
_ = s61
out("28.29", p28_G44, s59, p28_G45)
var v62 float64 = tr("28.30", float64((float64(id[float64](float64(-7.75)) / id[float64](float64(3))) * float64(id[int](int(0))))))
_ = v62
s64 := []p28_T1{(p28_T1{}), (p28_T1{p28_G45.F0})}
_ = s64
a65, b66, c67 := p28_va63(1, s64...)
_, _, _ = a65, b66, c67
out("28.31", a65, b66, c67, s64)
a65, b66, _ = p28_va63(1)
out("28.32", a65, b66)
a65, b66, c67 = p28_va63(0, (p28_T1{}))
out("28.33", a65, b66, c67)
out(fmt.Sprint(p28_va63(1, nil...)))
v62 = float64(float64(float64(v62 / v62) + v62) / float64(float64(1.0000001) + v62))
out("28.34", v62, p28_G45, s59)
for v68 := range s59 {
_ = v68
s72 := [][4]bool{([4]bool{true, false}), ([4]bool{true, true, false})}
_ = s72
a73, b74, c75 := p28_va71(1, s72...)
_, _, _ = a73, b74, c75
out("28.35", a73, b74, c75, s72)
a73, b74, _ = p28_va71(1)
out("28.36", a73, b74)
a73, b74, c75 = p28_va71(0, ([4]bool{false, true, true, true}))
out("28.37", a73, b74, c75)
out(fmt.Sprint(p28_va71(1, nil...)))
v68 = [...]int{int(0x2), v68}[uint(v68)%2] - int(1<<(p28_G45.F0[2]&63))
}
out("28.38", p28_G44, s59, p28_G45)
out("28.39", v62, s59, p28_G44, p28_G45)
}

// program 56
type p56_T1 struct {
	F0 [4]int64
	F1 uint32
	F2 [1]int
	F3 [1]int64
}

type p56_T2 struct {
	F0 int8
	F1 p56_T1
	F2 p56_T1
}

func p56_f3(a4 [2]float32) p56_T1 {
switch ((func() int { if (any(int(int(-11)))) != (any(p56_T2((p56_T2{int8(71), (p56_T1{([4]int64{int64(2)}), uint32(3), ([1]int{int(3)}), ([1]int64{int64(0)})}), (p56_T1{F3: ([1]int64{int64(9223372036854775806)})})})))) { return id[int](int(73)) | int(2) }; return id[int](int(0)) >> 64 }() & 3)) {
case 2:
a4 = ([2]float32{float32(a4[0] + a4[0]), a4[1]})
v5 := uint(uint(uint16(id[uint64](uint64(0)))) & (id[uint](uint(0o1777777777777777777776)) / 3 &^ (id[uint](uint(3)) >> (id[uint8](uint8(73)) & 71))))
_ = v5
_ = v5
}
a4[1] = a4[0]
return (p56_T1{([4]int64{int64(-70), int64(-9223372036854775808), int64(0b1)}), id[uint32](uint32(3)) << 1, ([1]int{}), ([1]int64{})})
}

func p56_f6(a7 map[uintptr]bool, a8 string, a9 float64) p56_T2 {
func() {
defer func() { out("56.1", recover()) }()
func() {
defer func() { x := recover(); out("56.2", x); panic(fmt.Sprint(x, "!")) }()
panic(id[int](int(9223372036854775806)) &^ int(-82))
}()
}()
return (p56_T2{F0: +id[int8](int8(-95)), F2: (p56_T1{([4]int64{int64(-9223372036854775808)}), uint32(2), ([1]int{}), ([1]int64{int64(2)})})})
}

var p56_G10 map[uint32]uintptr = (map[uint32]uintptr{})

var p56_G11 uint8 = uint8(0)

var p56_G12 [1]string = ([1]string{})

func p56_main() {
type T13 struct {
A string
B p56_T1
C struct{ D, E int8 }
}
l14 := T13{A: string(func(s16 string, n uint) string { return s16[n%uint(len(s16)+1):] }("", id[uint](uint(95)))), B: (p56_T1{([4]int64{int64(17), int64(9223372036854775807), int64(3)}), uint32(22), ([1]int{int(0)}), ([1]int64{})})}
_ = l14
l15 := l14
_ = l15
l15.C.D, l15.C.E = 5, l15.C.D
out("56.3", l14 == l15, l14, l15, fmt.Sprintf("%T %+v", l14, l15))
l14n := struct{ A string; B []p56_T1 }{"\xc3", []p56_T1{(p56_T1{F2: ([1]int{int(0x0)})})}}
_ = l14n
out("56.4", l14n)
l15p := [...]*T13{&l14, {}, nil}
_ = l15p
l15p[0].C.E = 9
out("56.5", l14.C, *l15p[1] == T13{}, l15p[2] == nil)
l15m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l15m
out("56.6", l15m)
out("56.7", p56_G11, p56_G12, p56_G10)
a17 := [4]uintptr{(id[uintptr](uintptr(0)) & uintptr(2)), id[uintptr](uintptr(21)) * uintptr(0), id[uintptr](uintptr(18446744073709551615)) >> id[uint8](uint8(1)), uintptr(len(p56_G12[0]))}
_ = a17
a18, p19 := a17, &a17
_, _ = a18, p19
for i, x := range a17 {
a17[(i+1)%4] = x
}
out("56.8", a17, a18, a17 == a18, *p19 == a17)
for i, x := range p19 {
p19[(i+1)%4] = x
}
out("56.9", a17, len(p19))
func(x [4]uintptr) { x[0] = p56_G10[id[uint32](uint32(0b1)) & uint32(184267250)]; out("56.10", x) }(a17)
out("56.11", a17)
g20 := [2][4]uintptr{a18, *p19}
_ = g20
g20[1][3], g20[0] = g20[0][1], g20[1]
out("56.12", g20)
switch x21 := any(p56_T2((p56_T2{F1: (p56_T1{([4]int64{int64(-9223372036854775808)}), uint32(4294967294), ([1]int{int(0)}), ([1]int64{})}), F0: int8(-39)}))).(type) {
case p56_T1:
_ = x21
out("56.13", x21)
type T22 struct {
A int
B uint8
C struct{ D, E int8 }
}
l23 := T22{A: x21.F2[0] | x21.F2[0], B: p56_G11}
_ = l23
l24 := l23
_ = l24
l24.C.D, l24.C.E = 5, l24.C.D
out("56.14", l23 == l24, l23, l24, fmt.Sprintf("%T %+v", l23, l24))
l23n := struct{ A int; B []uint8 }{x21.F2[0] << 7, []uint8{uint8(id[int16](int16(1)))}}
_ = l23n
out("56.15", l23n)
l24p := [...]*T22{&l23, {}, nil}
_ = l24p
l24p[0].C.E = 9
out("56.16", l23.C, *l24p[1] == T22{}, l24p[2] == nil)
l24m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l24m
out("56.17", l24m)
case map[bool]p56_T1:
_ = x21
v25 := any(any(int(-id[int](int(-38)) << ((id[int16](int16(0o0)) + int16('/')) & 7))))
_ = v25
_ = v25
default:
out("56.18", fmt.Sprintf("%T", x21))
}
out("56.19", a17, p56_G12, p56_G10)
p56_G12[0] += string([]byte(p56_G12[p56_G11%1]))
p56_G12[0] = string(cut(string(p56_G12[0])))
v26 := p56_f6((map[uintptr]bool{1: (false && true)}), " \x00", float64(float64(id[float64](float64(1.0000001)) + float64(0.5)) * any(float64(float64(1e10))).(float64)))
_ = v26
_ = v26
out("56.20", v26)
out("56.21", p56_G10, a17, p56_G11, v26, p56_G12)
}

// program 63
type p63_T1 struct {
	F0 [1]bool
}

type p63_T2 struct {
	F0 p63_T1
	F1 int8
}

type p63_T3 struct {
	F0 p63_T1
	F1 p63_T2
	F2 bool
	F3 int16
}

type p63_T4 struct {
	F0 p63_T2
	F1 bool
	F2 int
}

func p63_f5() (r6 p63_T1) {
r6.F0 = ([1]bool{r6.F0[0]})
r6 = (p63_T1{F0: ([1]bool{})})
return
}

type p63_M10 uint

func (m p63_M10) Val(x uint) p63_M10 { return p63_M10(uint(m) - (x - uint(m))) }

func (m *p63_M10) Inc() *p63_M10 {
	*m += 3
	return m
}

func (m *p63_M10) Do(x uint) { v := *m; { m := v; _ = m; *(&v) = p63_M10(uint(m) >> id[uint64](uint64(3)) - x) }; *m = v }

func p63_f7(a8 int32, a9 []p63_T2)  {
m11 := p63_M10(id[uint](uint(72)) & uint(2))
_ = m11
g12, h13 := m11.Val, m11.Inc
_, _ = g12, h13
var i14 any = m11
m11.Inc().Inc()
h13()
m11.Do(^id[uint](uint(0)))
out("63.1", m11, g12(2), i14, i14 == any(m11), i14.(p63_M10).Val(1))
out("63.2", (*p63_M10).Inc(&m11) == &m11)
out("63.3", m11)
for _, f := range []func(uint) p63_M10{m11.Val, m11.Val} {
m11++
out("63.4", f(1))
}
{
defer func(f func(uint) p63_M10) { out("63.5", f(1)) }(m11.Val)
m11--
}
v16 := ([3]bool)(([3]bool{id[int](int(3)) == int(9223372036854775807), false || true}))
_ = v16
p17 := &v16
_ = p17
p18 := &p17
_ = p18
**p18 = ([3]bool{v16[uint(a8)%3], v16[uint(a8)%3]})
out("63.6", v16, *p17)
*p18 = new([3]bool)
out("63.7", p17 == &v16, *p17, *p17 == v16)
*p17, *p18 = ([3]bool{}), &v16
out("63.8", *p17, p17 == *p18)
p18f := &p17[0]
_ = p18f
*p18f = id[float32](float32(0x1.8p1)) != float32(-7.75)
out("63.9", v16)
}

func p63_f19(a20 int, a21 []bool, a22 map[[2]uint8]bool)  {
a21 = ([]bool{((p63_T2{(p63_T1{}), int8(0)})) == ((p63_T2{(p63_T1{F0: ([1]bool{true})}), int8(-128)})) && false, (([4]int32{int32(-2147483648), int32(2), int32(2), int32(3)})) == (([4]int32{int32(-78), int32(1629853206)})), at(a21, id[uint](uint(2)) * uint(0)), at(a21, -id[uint](uint(56)))})
f25 := func() (r23 uint32, e24 error) {
defer out("63.10", r23)
r23 = r23 / 5 - uint32(id[uintptr](uintptr(2)))
defer func() { r23 = r23 & uint32(len(id[string]("0世"))) }()
defer out("63.11", r23)
r23 = uint32(int(len(id[string]("bc\xc3"))))
return tr("63.12", -r23), nil
}
v26, v27 := f25()
_, _ = v26, v27
out("63.13", v26, v27)
x28 := uintptr(id[uintptr](uintptr(8651493839762183398)))
_ = x28
out("63.14", x28, uint32(x28), int8(uint32(x28)), int16(int8(uint32(x28))))
out("63.15", float32(x28), float64(x28), float32(float64(x28)))
x29 := float64(x28) / 3
_ = x29
out("63.16", x29, float32(x29), float64(x29), int64(int16(f2i(float64(x29)))), uint8(f2i(float64(x29))))
a21 = ([]bool{false, true, false})
}

func p63_g32[T integer](x, y T, n int) T {
y *= func() T { if (([2]int64{})) != (([2]int64{int64(9223372036854775807)})) { return y << (id[int64](int64(-75)) & 63) }; return ^y }()
g33 := 0
_ = g33
L34:
g33++
{
for v35, v36 := range string(rune(int32(id[uint8](uint8(145))))) {
_, _ = v35, v36
var v38 p63_T4
_ = v38
x = y
}
}
if g33 < 4 {
goto L34
}
return T(len(string(func(s39 string, n uint) string { return s39[n%uint(len(s39)+1):] }("\xed\xa0\x80", id[uint](uint(2)))))) + x
}

func p63_g40[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
	lo, hi = min(a, b), max(a, b)
	for _, x := range rest {
		if x < lo {
			lo = x
		} else if hi < x {
			hi = x
		}
		sum += x
	}
	switch any(sum).(type) {
	case string:
		sum += a
	case int8, uint8:
		sum += b + b
	}
	return
}

func p63_f30(a31 bool)  {
out("63.17", p63_g32[uint](max(id[uint](uint(0)), uint(2)), min(id[uint](uint(18446744073709551615)), uint(0x2bcdf6b4434a7905)), id[int](int(2)) ^ int(0b10)))
out("63.18", p63_g32(-id[int64](int64(2)), id[int64](int64(3197932497394014918)) ^ int64(-9223372036854775808), int(id[int8](int8(0)))))
out("63.19", p63_g32(id[uint64](uint64(0xfffffffffffffffe)) - uint64(1), id[uint64](uint64(18446744073709551614)) ^ uint64(44), id[int](int(1)) & int(1)))
r41, r42, r43 := p63_g40(float32(id[float32](float32(1.0000001)) / id[float32](float32(0.5))), float32(id[float32](float32(0x1.8p1)) - float32(0.5)))
_, _, _ = r41, r42, r43
out("63.20", r41, r42, r43)
r44, r45, r46 := p63_g40(float64(id[float64](float64(3)) * float64(3)), float64(id[float64](float64(0.5)) / id[float64](float64(16777217))), float64(id[int16](int16(1))), float64(id[float64](float64(3)) + float64(0.5)), float64(id[float64](float64(1e-3)) + float64(1e-3)))
_, _, _ = r44, r45, r46
out("63.21", r44, r45, r46)
switch x47 := any(p63_T1((p63_T1{([1]bool{})}))).(type) {
case p63_T4:
_ = x47
out("63.22", x47)
case int32, p63_T3:
out("63.23", x47)
try("63.25", func() {
x := make([]int, 3, 4)
_ = x
i, j := 0, 0
_, _ = i, j
_, _ = i, j
y := x[i:j]
_ = y
out("63.24", y, cap(y))
})
default:
out("63.26", fmt.Sprintf("%T", x47))
}
s48 := []string{string(func(s51 string, n uint) string { return s51[n%uint(len(s51)+1):] }("\né", id[uint](uint(18446744073709551614)))), [...]string{"\"世 ", "\"\U0001F600é\n"}[1], string(func(s52 string, n uint) string { return s52[n%uint(len(s52)+1):] }("bc\n", id[uint](uint(2628848691716416503)))), string(cut(string(id[string]("\U0001F600\u00e9\"bc") + "\xff")))}
_ = s48
s49 := s48[0:1:2]
_ = s49
out("63.27", s49, len(s49), cap(s49))
out("63.28", copy(s48[4:], s48[2:]))
c53 := cap(s49)
_ = c53
s49 = append(s49, string(cut(string(id[string]("世") + "世\xe4\xb8\xc3"))), "\t")
if len(s49) > c53 {
s49 = clip(s49)
}
out("63.29", s48, s49, len(s49), cap(s49))
s50 := append([]string(nil), s49...)
_ = s50
_ = s50
s54 := make([][]string, 3)
_ = s54
for i := range s54 {
s54[i] = append(s54[i], s48...)
s54[i][i] = string(cut(string(id[string]("世\xe4\xb8bc世") + "\xe4\xb80é")))
}
out("63.30", s54)
for v55 := range int64(4) {
_ = v55
if (any(bool(a31)).(bool)) {
return
}
try("63.32", func() {
x := string(cut(string(id[string]("bc\U0001F600bc\xc3") + "\u00e9")))
_ = x
i := (id[int](int(0x1)) % 1 * (id[int](int(-9223372036854775808)) * int(-9223372036854775808))) & 3
_ = i
out("63.31", x[i:], x[:i])
})
}
}

var p63_G57 string = [...]string{string([]rune(id[string]("\n\u00e9\xc3\t"))), string(rune(19990)), string(cut(fmt.Sprint(int(-452178219571029835))))}[1]

var p63_G58 p63_T2 = (p63_T2{F1: id[int8](int8(3)) % (id[int8](int8(-128)) | 1), F0: (p63_T1{F0: ([1]bool{true})})})

var p63_G59 []int = ([]int{int(1<<(id[uint](uint(1))&63)), id[int](int(2)) - int(9223372036854775807), ^id[int](int(2)), int(9223372036854775806)})

func p63_main() {
p63_G59 = ([]int{(id[int](int(0)) ^ int(-9223372036854775808)) &^ (id[int](int(9223372036854775806)) & int(2)), int(9223372036854775807), int(len(p63_G57)), any(int(int(len(id[string](""))))).(int)})
out("63.33", p63_G58, p63_G59, p63_G57)
p63_G59 = p63_G59
p63_f7(int32(id[uintptr](uintptr(1)) & uintptr(15108392811522726043)), ([]p63_T2{p63_G58, (p63_T2{p63_G58.F0, p63_G58.F1}), (p63_T2{p63_G58.F0, int8(68)})}))
p63_G58.F0 = p63_G58.F0
out("63.34", p63_G58, p63_G59, p63_G57)
out("63.35", p63_G57, p63_G58, p63_G59)
}

// program 84
type p84_T1 struct {
	F0 int64
	F1 int
}

func p84_f2(a3 int) (r4 int16) {
for a3 = range int(0) {
a3 = int(len(id[string]("\xe4\xb8\xed\xa0\x80")))
}
if v7 := uint32(^(id[uint32](uint32(4294967294)) &^ uint32(0b101000))); v7 == v7 && (!false && false) {
v8 := ([2]p84_T1{(p84_T1{F1: (a3 ^ a3), F0: id[int64](int64(2)) | int64(0)}), (p84_T1{})})
_ = v8
_ = v8
}
return
}

func p84_f9() any {
var v10 uint64 = uint64(p84_f2(int(1)))
_ = v10
const k11 = (^((len("xyz") % 2) / (757614263864 * (65537 * len("xyz")))))
out("84.1", int8(k11), int64(k11), int32(k11))
v10 = v10 ^ (v10 >> id[uint](uint(1)) + v10 & v10)
m12 := map[[2]uint8]int{[2]uint8{0, 3}: int(1), [2]uint8{1, 3}: int(id[int64](int64(9223372036854775806)))}
_ = m12
v13, v14 := m12[[2]uint8{0, 3}]
_, _ = v13, v14
out("84.2", v13, v14)
delete(m12, [2]uint8{3, 5})
v15, v16 := m12[[2]uint8{0, 3}]
_, _ = v15, v16
out("84.3", v15, v16)
m12[[2]uint8{2, 0}] = int(uint32(len(id[string]("\xed\xa0\x80\n"))))
out("84.4", len(m12))
n17 := 0
_ = n17
for k, v := range m12 {
_, _ = k, v
n17 += len(fmt.Sprint(k, v))
delete(m12, k)
}
out("84.5", n17, len(m12))
return any(nil)
}

var p84_G18 []int64 = ([]int64{id[int64](int64(-8263996651410275370)) + int64(0x2)})

var p84_G19 uint = id[uint](uint(1)) % ((id[uint](uint(0)) | uint(95)) | 1)

type p84_I34 interface{ Area(int) int }

type p84_A35 struct{ w, h int }

func (a p84_A35) Area(k int) int { return a.w*a.h + k }

type p84_B36 struct{ r []int }

func (b *p84_B36) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p84_F37 func(int) int

func (f p84_F37) Area(k int) int { return f(k) * 2 }

func p84_g46[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
	lo, hi = min(a, b), max(a, b)
	for _, x := range rest {
		if x < lo {
			lo = x
		} else if hi < x {
			hi = x
		}
		sum += x
	}
	switch any(sum).(type) {
	case string:
		sum += a
	case int8, uint8:
		sum += b + b
	}
	return
}

func p84_main() {
a20 := [4]int{max(id[int](int(1)), int(-8309527410671478157), id[int](int(-8694497875907236304)) << 200), -id[int](int(-9223372036854775808)), int(p84_G19), int(f2i(float64(-1e30)))}
_ = a20
a21, p22 := a20, &a20
_, _ = a21, p22
for i, x := range a20 {
a20[(i+1)%4] = x
}
out("84.6", a20, a21, a20 == a21, *p22 == a20)
for i, x := range p22 {
p22[(i+1)%4] = x
}
out("84.7", a20, len(p22))
func(x [4]int) { x[0] = id[int](int(1)) % (id[int](int(1)) | 1); out("84.8", x) }(a20)
out("84.9", a20)
g23 := [2][4]int{a21, *p22}
_ = g23
g23[1][0], g23[0] = g23[0][1], g23[1]
out("84.10", g23)
v24 := ptrto(int16(int16(id[int8](int8(0b1)) & int8(0))))
_ = v24
_ = v24
for v25 := range seq("84.12", 1) {
_ = v25
defer out("84.11", v25)
for v28, v29 := range "\t\n" {
out("84.13", v28, v29)
p84_G18 = ([]int64{int64(len(string(func(s31 string, n uint) string { return s31[n%uint(len(s31)+1):] }("é \t\t", p84_G19))))})
}
p84_G18 = ([]int64{id[int64](int64(-256837007910654538)) >> p84_G19 &^ (id[int64](int64(-7801278292981966621)) ^ int64(3)), (int64(f2i(float64(0))) % 16), (id[int64](int64(-9223372036854775808)) | int64(-492469708173815790)) % 9223372036854775807, tr("84.14", id[int64](int64(-9223372036854775808)) % 10)})
v32 := p84_f9()
_ = v32
_ = v32
out("84.15", v32)
}
out("84.16", a20, p84_G18, p84_G19)
var v33 []p84_T1
_ = v33
out("84.17", p84_G19, a20, p84_G18)
x38 := []p84_I34{p84_A35{9, 7}, &p84_B36{}, (*p84_B36)(nil), p84_F37(func(k int) int { return k + 5 }), nil}
_ = x38
for i, x39 := range x38 {
switch y := x39.(type) {
case nil:
out("84.18", i, y == nil)
case p84_A35:
y.w++
out("84.19", i, y.w, y.Area(1), x39.Area(1), x39 == p84_I34(p84_A35{1, 2}))
case *p84_B36:
out("84.20", i, y == nil, x39 == nil, y.Area(2), x39.Area(3), x39 == x39)
default:
out("84.21", i, x39.Area(4))
}
}
try("84.22", func() { out("84.23", x38[1] == x38[0]) })
_, o40 := any(p84_A35{}).(p84_I34)
_, _ = 0, o40
out("84.24", o40)
out("84.25", p84_G19, v33, a20)
p84_G18 = ([]int64)(nil)
v41 := p84_f9()
_ = v41
_ = v41
out("84.26", v41)
out("84.27", v33, p84_G19, a20)
w42 := 0
_ = w42
for {
w42++
if w42 > 2 {
break
}
if ((id[uintptr](uintptr(3)) - uintptr(3) <= -id[uintptr](uintptr(30)))) {
continue
}
}
p84_G18 = p84_G18
for v44 := range 5 {
_ = v44
r47, r48, r49 := p84_g46(string(func(s50 string, n uint) string { return s50[n%uint(len(s50)+1):] }("0", p84_G19)), string(rune(id[int32](int32(3)))), string([]byte(id[string]("世\xe4\xb8\x00\""))), func() string { if false { return "" }; return "\xed\xa0\x80é\u00e9xyz" }())
_, _, _ = r47, r48, r49
out("84.28", r47, r48, r49)
r51, r52, r53 := p84_g46(float32(id[uint32](uint32(0))), float32(0.1), float32(id[int8](int8(127))), float32(id[float32](float32(0)) + float32(-2.25)), float32(id[float64](float64(-1e30))))
_, _, _ = r51, r52, r53
out("84.29", r51, r52, r53)
v41 := (p84_T1{id[int64](int64(3)) & int64(3049665117587861661) << tr("84.30", id[uint8](uint8(1))), int(func() int { if false { return v44 }; return v44 }())})
_ = v41
_ = v41
p84_G18 = ([]int64{v41.F0, v41.F0})
}
out("84.31", v41, p84_G18, p84_G19)
out("84.32", p84_G19, v41, v33, p84_G18, a20)
}

// program 100
type p100_T1 struct {
	F0 int
	F1 uint16
	F2 any
}

type p100_T2 struct {
	F0 [4]int
	F1 float32
	F2 []int64
	F3 uintptr
}

func p100_f3(a4 [1]int) (r5 int) {
for v6, v7 := range a4 {
_, _ = v6, v7
r5 = +v7
}
switch (func() int { if (([2]float64{})) != (([2]float64{float64(0.5)})) { return a4[uint(r5)%1] + a4[uint(r5)%1] }; return int(1<<(id[uint](uint(0))&63)) }()) {
case 37, 45:
case 31:
{
if ((([3]int{1: r5})) == (([3]int{0: r5})) || (([1]bool{})) == (([1]bool{false}))) {
for v11 := int(0); v11 < 5; v11++ {
var v13 [1][4]int8 = ([1][4]int8{func() [4]int8 { if false || false { return ([4]int8{int8(-37), int8(126)}) }; return ([4]int8{int8(126), int8(-96), int8(3)}) }()})
_ = v13
r5--
}
goto L10
}
{
switch {
case (any(([1]int)(a4))) != (any(float64(float64(-2.25)))):
case (([2]uint{})) == (([2]uint{uint(0), uint(0xae82920f0a954ddd)})):
a4, a4 = a4, a4
v14 := int(^r5)
_ = v14
_ = v14
case any(int64(int64(3))).(int64) > func() int64 { if false { return int64(2) }; return int64(0o777777777777777777777) }():
case (([2]bool{true})) == (([2]bool{true, true})):
a4[uint(r5)%1] = a4[uint(r5)%1]
}
a4[uint(r5)%1] = int(1<<(id[uint](uint(0x6ad44ab1d9cc7036))&7))
}
L10:
;
}
case 34, 9, r5:
a4 = ([1]int{})
for v15, v16 := range string([]byte(string(cut(fmt.Sprint(uint8(0b0)))))) {
_, _ = v15, v16
var v18 string = string([]byte(string(cut(string("" + string(cut(string(id[string]("\xc3\nbc") + "é"))))))))
_ = v18
}
}
v19 := uintptr((func() uintptr { if any(bool(true)).(bool) { return id[uintptr](uintptr(18446744073709551615)) % (id[uintptr](uintptr(0b11)) | 1) }; return id[uintptr](uintptr(0)) << 32 }() >> 8))
_ = v19
_ = v19
a4[uint(r5)%1] = r5
r5 = any(int(int(v19 >> (a4[0] & 63)))).(int)
return
}

func p100_f20(a21 int, a22 uint64, a23 bool) (r24 uintptr, r25 map[string][4]float64) {
c26, c27 := make(chan int, 1), make(chan string, 1)
_, _ = c26, c27
var n28 chan int
_ = n28
c26 <- 1
select {
case c26 <- tr("100.1", 2):
out("100.2")
case c27 <- tr("100.3", "s"):
out("100.4", len(c26), <-c27)
}
try("100.6", func() {
x := []int{1, 2}[:(int(id[uint16](uint16(1))) &^ a21)&1+1]
_ = x
out("100.5", [2]int(x))
})
return
}

var p100_G29 any = any(float32(float32(-1e30)))

type p100_A35 struct {
	X int8
	Y uint
}

func (a p100_A35) Get(x int8) int8 {
	return a.X
}

func (a *p100_A35) Set(x int8) {
	a.X, a.Y = [...]int8{x, int8(126)}[a.Y%2], uint(3)
}

func (a p100_A35) Name() string { return fmt.Sprint("A", a.X) }

type p100_B36 struct {
	*p100_A35
	Z int
}

type p100_C37 struct {
	N string
	p100_B36
	X int8
}

type p100_I38 interface {
	Get(int8) int8
	Name() string
}

func p100_main() {
func() {
defer func() {
r := recover()
_ = r
_, a := r.(*runtime.PanicNilError)
_, _ = 0, a
e, b := r.(error)
_, _ = e, b
var re runtime.Error
out("100.7", a, b, b && errors.As(e, &re))
}()
panic(nil)
}()
out("100.8", p100_G29)
p100_G29, p100_G29 = any(float32(float32(1e-3))), any(([4]uint16)(([4]uint16{uint16(0), uint16(1), uint16(0), uint16(65534)})))
f32 := func() (r30 string, e31 error) {
defer out("100.9", r30)
r30 = string(cut(string("a\x00" + r30)))
return r30, nil
}
v33, v34 := f32()
_, _ = v33, v34
out("100.10", v33, v34)
out("100.11", p100_G29)
c39 := p100_C37{"n", p100_B36{&p100_A35{[...]int8{int8('~'), int8(0o62), int8(-125)}[1], id[uint](uint(0)) * uint(1)}, 5}, 3}
_ = c39
g40 := c39.Get
_ = g40
h41 := c39.Set
_ = h41
c39.Set(int8(id[int8](int8(127))))
out("100.12", c39.p100_B36.X, c39.X, c39.Y, c39.Z, c39.Name())
out("100.13", g40((id[int8](int8(-1)) / 2)))
h41(any(int8(int8(-81))).(int8))
out("100.14", c39.p100_A35.X, c39.Get(1))
var i42 p100_I38 = &c39
g40i := i42.Get
_ = g40i
c39.Set(int8(id[uint16](uint16(65534))))
out("100.15", i42.Name(), i42.Get(2), g40i(2))
d43 := c39
_ = d43
d43.Y = uint(1<<(id[uint](uint(3))&63))
d43.Z++
out("100.16", c39.Y, d43.Y, c39.Z, d43.Z)
out("100.17", p100_A35.Get(p100_A35{int8(f2i(float64(-1e30))), uint(0)}, 3), (*p100_A35).Name(c39.p100_A35), p100_C37.Name(c39))
s44 := [][2]int64{([2]int64{}), ([2]int64{int64(-9223372036854775808)}), tr("100.18", ([2]int64{int64(9223372036854775807), int64(2)})), ([2]int64{int64(3897674208409908070)})}
_ = s44
s45 := s44[2:4:4]
_ = s45
out("100.19", s45, len(s45), cap(s45))
out("100.20", copy(s44[4:], s44[2:]))
out("100.21", s44, s45, len(s45), cap(s45))
s46 := append([][2]int64(nil), s45...)
_ = s46
_ = s46
out("100.22", s44, p100_G29)
}

// program 108
type p108_T1 struct {
	F0 [2]int32
	F1 int
}

func p108_f2(a3 int) (r4 p108_T1) {
r4 = func() p108_T1 { if true { return (p108_T1{r4.F0, r4.F1}) }; return r4 }()
return r4
}

func p108_f5() p108_T1 {
L7:
for v6 := range 1 {
_ = v6
v6 = v6 * v6 >> 32 | v6 * int(len(id[string]("\x00aé\t")))
v6 = int(0)
switch _ = [...]int{v6, v6}[uint(v6)%2]; ((max(id[uint64](uint64(0)), uint64(80), id[uint64](uint64(18446744073709551614)) | uint64(15216711377939379401)) >> (min(id[int32](int32(2)), int32(-20)) & 7) & 3)) {
case 1:
if (false && false || (true || false)) {
return (p108_T1{func() [2]int32 { if false { return ([2]int32{int32(2147483646), int32(2147483646)}) }; return ([2]int32{}) }(), v6 % 16})
}
for v8 := range v6 & 3 {
_ = v8
v8, v8 = v8, v8
if (any(bool(id[float64](float64(3)) == float64(3))).(bool)) {
break L7
}
}
fallthrough
case 3:
for v10, v11 := range string(rune(1114112)) {
_, _ = v10, v11
v13 := uint8(id[uint8](uint8(1)) / 255)
_ = v13
_ = v13
v13, v13 = v13, v13
}
case 0:
if (((p108_T1{([2]int32{}), int(3)})) != ((p108_T1{([2]int32{1: int32(3)}), int(1)}))) {
v6 = v6
} else {
if (id[uint16](uint16(1)) / 9 > (id[uint16](uint16(24)) * uint16(0b0))) {
break
}
v6 >>= (uint8(id[uint8](uint8(255))) | (id[uint8](uint8(255)) ^ uint8(0)))
v6 = ((int(id[int8](int8(1))) ^ int(id[int](int(2)))) &^ ((v6 + v6) % 10))
}
default:
for v14 := range v6 & 3 {
_ = v14
v14 = (((v6 ^ v14) &^ (v14 % 16)) - max(int(id[uint32](uint32(0))), v6 - v6))
var v16 bool
_ = v16
}
}
}
if true {
} else {
v17 := int(int(f2i(float64(float64(1e-3) * float64(id[float64](float64(0)) / id[float64](float64(-7.75)))))))
_ = v17
_ = v17
v17, v17 = int(+id[int64](int64(0x1))), (v17 ^ v17) << (id[uint16](uint16(3)) | uint16(0o3))
v17 = int(f2i(float64(16777217)))
}
return (p108_T1{([2]int32{}), min(id[int](int(32)), int(0x0))})
}

func p108_f18(a19 float64)  {
a19 -= a19
s20 := any(string(string([]rune(id[string]("世\x00éa"))))).(string)
_ = s20
b21 := []byte(s20)
_ = b21
for i := range b21 { b21[i] ^= 167 }
out("108.1", s20, string(b21), len([]rune(string(b21))), []rune(s20), string(b21) < s20)
for i, c := range string(b21) {
out("108.2", i, c, string(c), string(b21)[i])
}
b21 = append(b21, s20...)
out("108.3", b21, copy(b21, "zz"), string(b21[:min(len(b21), 3)]))
}

var p108_G23 bool = ((([3]bool{false, false, true})) != (func() [3]bool { if true { return ([3]bool{2: true}) }; return ([3]bool{false, false}) }()))

func p108_main() {
p108_f18(float64(float64(id[int16](int16(32766))) + float64((id[float64](float64(1.0000001)) * float64(0.5)))))
p108_f18(float64(float64(-7.75) + -id[float64](float64(-1e30))))
p108_G23 = !p108_G23
p108_G23 = p108_G23
out("108.4", p108_G23)
}

// program 120
type p120_T1 int64

func p120_f2() p120_T1 {
return p120_T1(-60)
}

func p120_f3() (r4 p120_T1) {
if ^id[int](int(3)) <= int(f2i(float64(-7.75))) {
v5 := bool(id[string]("bc\u00e9\U0001F600") == " \xc3\xff\t" || tr("120.1", id[bool](true)))
_ = v5
p6 := &v5
_ = p6
p7 := &p6
_ = p7
**p7 = v5
out("120.2", v5, *p6)
*p7 = new(bool)
out("120.3", p6 == &v5, *p6, *p6 == v5)
*p6, *p7 = id[string]("éa") >= "\u00e9世", &v5
out("120.4", *p6, p6 == *p7)
}
return
}

func p120_f8(a9 uint64) (r10 int) {
func() {
c := make(chan int)
_ = c
go func() {
defer close(c)
defer func() { out("120.5", recover()) }()
runtime.Goexit()
out("120.6")
}()
<-c
}()
try("120.8", func() {
x := string(cut(fmt.Sprint(false)))
_ = x
i := (func() int { if true && true { return int(id[int8](int8(0))) }; return r10 }()) & 3
_ = i
out("120.7", x[i])
})
return r10
}

var p120_G11 int = int(2) * int(id[int](int(1)))

func p120_main() {
x12 := int64(+id[int64](int64(9223372036854775806)))
_ = x12
for _, n := range []int32{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("120.9", x12<<n, x12>>n, int64(1)<<n - 1, ^x12>>n)
}
out("120.10", p120_G11)
a13 := [4]int{p120_G11 >> 15, p120_G11 - p120_G11, p120_G11 * p120_G11, p120_G11}
_ = a13
a14, p15 := a13, &a13
_, _ = a14, p15
for i, x := range a13 {
a13[(i+1)%4] = x
}
out("120.11", a13, a14, a13 == a14, *p15 == a13)
for i, x := range p15 {
p15[(i+1)%4] = x
}
out("120.12", a13, len(p15))
func(x [4]int) { x[0] = p120_G11; out("120.13", x) }(a13)
out("120.14", a13)
g16 := [2][4]int{a14, *p15}
_ = g16
g16[1][0], g16[0] = g16[0][1], g16[1]
out("120.15", g16)
switch (((id[int64](int64(9223372036854775806)) << (id[uint](uint(1)) & 71) - int64(1<<(id[uint](uint(18446744073709551614))&7))) & 3)) {
case 2:
default:
f17 := func() p120_T1 {
out("120.17", min(id[int32](int32(0o17777777777)) | int32(-2147483648), int32(f2i(float64(0))), int32(id[uint8](uint8(2))), func() int32 { if true { return int32(3) }; return int32(3) }()), max(id[int32](int32(0o17777777777)) | int32(-2147483648), int32(f2i(float64(0))), int32(id[uint8](uint8(2))), func() int32 { if true { return int32(3) }; return int32(3) }()))
z18 := complex(float64(1), float64(-4))
_ = z18
z18 = z18*z18 + 1 - 3i
out("120.18", z18, real(z18), imag(z18), z18 == z18, -z18)
return p120_T1(f2i(float64(1e10))) % 9223372036854775807
}
v19 := f17()
_ = v19
_ = v19
out("120.19", v19)
v20 := f17()
_ = v20
_ = v20
out("120.20", v20)
}
try("120.21", func() {
panic(error(nil))
})
s21 := []int{[...]int{int(93), p120_G11}[uint(p120_G11)%2], p120_G11, id[int](int(3)) % 100, a13[2] &^ a13[uint(p120_G11)%4], int(3) ^ a13[3], a13[3]}
_ = s21
s22 := s21[4:6:6]
_ = s22
out("120.22", s22, len(s22), cap(s22))
c24 := cap(s22)
_ = c24
s22 = append(s22, p120_G11, a13[uint(p120_G11)%4], int(id[uint64](uint64(16230192005921749948))))
if len(s22) > c24 {
s22 = clip(s22)
}
out("120.23", copy(s21[1:], s21[6:]))
c25 := cap(s22)
_ = c25
s22 = append(s22, a13[uint(p120_G11)%4], p120_G11 >> (p120_G11 & 7))
if len(s22) > c25 {
s22 = clip(s22)
}
out("120.24", s21, s22, len(s22), cap(s22))
s23 := append([]int(nil), s22...)
_ = s23
_ = s23
L28:
for _, v27 := range a13 {
_ = v27
if (!false) {
continue L28
}
switch x29 := any(([][3]uint8)(([][3]uint8{([3]uint8{2: uint8(0)}), ([3]uint8{2: uint8(0o62)}), ([3]uint8{2: uint8(0b11)})}))).(type) {
case [][3]uint8:
_ = x29
out("120.25", x29)
case nil:
out("120.26", x29)
default:
out("120.27", fmt.Sprintf("%T", x29))
}
var v30 int = a13[0] << (uint64(id[uint16](uint16(2))) &^ (id[uint64](uint64(1)) >> (id[int16](int16(1)) & 127)) & 71)
_ = v30
}
try("120.29", func() {
m := map[any]int{1: 2}
_ = m
k := any(map[int]int{})
_ = k
out("120.28", m[k])
})
out("120.30", s21, p120_G11, a13)
out("120.31", a13, p120_G11, s21)
}

// program 128
type p128_T1 int32

type p128_T2 struct {
	F0 uint64
	F1 p128_T1
}

type p128_T3 uint16

type p128_T4 struct {
	F0 int
	F1 p128_T3
	F2 int
}

func p128_f5(a6 [1]bool, a7 string) (r8 uint) {
for v9, v10 := range string([]byte(a7)) {
_, _ = v9, v10
if v12 := int(int(id[uint](uint(3))) / (-9223372036854775808)); v12 == v12 && (!a6[0]) {
for v13 := range v9 & 3 {
_ = v13
if ((((p128_T2{F1: p128_T1(-2147483648)})) == ((p128_T2{uint64(3), p128_T1(0)})))) {
continue
}
v10 = v10 ^ int32(any(int32(v10)).(int32))
if (a6[r8%1] || a6[0]) {
break
}
}
a6[0], v9 = func() bool { if a6[uint(v9)%1] { return (any(string(a7))) != (any(p128_T3(p128_T3(1)))) }; return a6[uint(v12)%1] }(), int(id[int16](int16(32766)) - int16(3))
} else {
switch (id[string]("xyz\t\xe4\xb8")) {
case "b":
v12 = v12 / ((v9 + v9) | 1)
v15 := ([4]p128_T2{(p128_T2{uint64(id[uintptr](uintptr(2))), [...]p128_T1{p128_T1(2), p128_T1(0b1111111111111111111111111111111)}[uint(v10)%2]}), (p128_T2{F1: p128_T1(-46860851), F0: uint64(3)}), (p128_T2{id[uint64](uint64(0)) | uint64(15712613002009643894), id[p128_T1](p128_T1(2)) | p128_T1(3)})})
_ = v15
_ = v15
case "é":
v12, v12 = v12, v12
case "a":
v12 -= v12
if (a6[0]) {
continue
}
}
w16 := 0
_ = w16
for w16 < 4 {
w16++
r8--
}
}
}
return uint(len(string(rune(id[int32](int32(0))))))
}

func p128_f18(a19 [4]uint16, a20 p128_T3, a21 bool) (uint32, p128_T4) {
m22 := map[string][2]uintptr{"\xff": ([2]uintptr{uintptr(2), uintptr(2)}), "é": ([2]uintptr{uintptr(2), uintptr(2)})}
_ = m22
m22["é"] = ([2]uintptr{uintptr(1<<(id[uint](uint(0))&7)), uintptr(len(id[string]("\U0001F600 ")))})
delete(m22, "k1")
out("128.1", len(m22))
out("128.2", m22)
n23 := 0
_ = n23
for k, v := range m22 {
_, _ = k, v
n23 += len(fmt.Sprint(k, v))
}
out("128.3", n23, len(m22))
switch x24 := func() any { if func() bool { if a21 { return a21 }; return true }() { return any(([3]float64)(([3]float64{float64(1)}))) }; return any(uint16(a19[1])) }().(type) {
case map[[2]uint8]int32:
_ = x24
s25 := []p128_T3{p128_T3(1<<(id[uint](uint(1572679745073150334))&63)), p128_T3(93), [...]p128_T3{p128_T3(3), p128_T3(0), p128_T3(0)}[a20%3], a20, (a20 & p128_T3(3)), a20}
_ = s25
s26 := s25[4:4:6]
_ = s26
out("128.4", s26, len(s26), cap(s26))
c28 := cap(s26)
_ = c28
s26 = append(s26, p128_T3(id[int8](int8(127))), a20)
if len(s26) > c28 {
s26 = clip(s26)
}
out("128.5", s25, s26, len(s26), cap(s26))
s27 := append([]p128_T3(nil), s26...)
_ = s27
_ = s27
default:
out("128.6", fmt.Sprintf("%T", x24))
}
return uint32(0b10), (p128_T4{F0: id[int](int(-9223372036854775808)) | int(2), F2: id[int](int(9223372036854775806)) | int(2), F1: (p128_T3(0) & a20)})
}

var p128_G29 [1]int = ([1]int{})

var p128_G30 map[[2]uint8]int = (map[[2]uint8]int{[2]uint8{0, 4}: int(-7870743730721156493)})

var p128_G31 map[string]int32 = (map[string]int32{})

type p128_A38 struct {
	X uint
	Y string
}

func (a p128_A38) Get(x uint) uint {
	return ^(id[uint](uint(2)) % (a.X | 1))
}

func (a *p128_A38) Set(x uint) {
	a.X, a.Y = uint(18446744073709551614), func() string { if (any(float32(float32(1e-3)))) == (any(([1]bool)(([1]bool{false})))) { return string(cut(string((a.Y + a.Y)))) }; return string(cut(string(a.Y + "\n世xyza"))) }()
}

func (a p128_A38) Name() string { return fmt.Sprint("A", a.X) }

type p128_B39 struct {
	p128_A38
	Z int
}

type p128_C40 struct {
	N string
	*p128_B39
	X int8
}

type p128_I41 interface {
	Get(uint) uint
	Name() string
}

func (b *p128_B39) Name() string { return fmt.Sprint("B", b.Z, b.p128_A38.Name()) }

func p128_main() {
for v32, v33 := range string(cut(string(string([]rune(id[string]("0\xed\xa0\x80\xc3"))) + "\xed\xa0\x80"))) {
out("128.7", v32, v33)
func() {
defer func() { out("128.8", recover()) }()
defer func() {
defer func() { out("128.9", recover()) }()
panic("inner")
}()
panic(int(id[int16](int16(0b111111111111111))))
}()
}
out("128.10", p128_G31, p128_G29)
w35 := 0
_ = w35
for w35 < 5 {
w35++
var v37 p128_T4 = (p128_T4{min(int(id[uint16](uint16(0b10100101000111))), p128_G29[uint(w35)%1] - p128_G29[uint(w35)%1]), p128_T3(len(string(cut(string(id[string]("") + "\u00e9\xff\""))))), w35})
_ = v37
}
out("128.11", p128_G29, p128_G31)
c42 := p128_C40{"n", &p128_B39{p128_A38{id[uint](uint(18446744073709551614)) | uint(1), string(rune(55296))}, 5}, 3}
_ = c42
g43 := c42.Get
_ = g43
h44 := c42.Set
_ = h44
c42.Set(uint(len(id[string]("\xff\xff"))))
out("128.12", c42.p128_B39.X, c42.X, c42.Y, c42.Z, c42.Name())
out("128.13", g43(+id[uint](uint(18446744073709551614))))
h44(p128_f5(([1]bool{}), "\xff世\t"))
out("128.14", c42.p128_A38.X, c42.Get(1))
var i45 p128_I41 = &c42
g43i := i45.Get
_ = g43i
c42.Set(uint(len(id[string]("xyz"))))
out("128.15", i45.Name(), i45.Get(2), g43i(2))
d46 := c42
_ = d46
d46.Y = func() string { if false { return "世\x00" }; return "\xff\U0001F600" }()
d46.Z++
out("128.16", c42.Y, d46.Y, c42.Z, d46.Z)
out("128.17", p128_A38.Get(p128_A38{min(id[uint](uint(18446744073709551614)), uint(3348904688595930148)), string(rune(1114112))}, 3), (*p128_A38).Name(&c42.p128_A38), "")
out("128.18", p128_G31, p128_G29)
x47 := int32(id[int32](int32(0)) / 1 ^ int32(id[int64](int64(-9223372036854775808))))
_ = x47
out("128.19", x47, uint(x47), uint8(uint(x47)), uint32(uint8(uint(x47))))
out("128.20", float32(x47), float64(x47), float32(float64(x47)))
x48 := float32(x47) / 3
_ = x48
out("128.21", x48, float32(x48), float64(x48), int64(int16(f2i(float64(x48)))), uint8(f2i(float64(x48))))
func() {
defer func() { out("128.22", recover()) }()
defer recover()
defer panic(id[int](int(0b111111111111111111111111111111111111111111111111111111111111110)) >> (id[int8](int8(3)) & 7))
}()
switch {
case (any(uint16(uint16(24428)))) == (any(float32(float32(-1e30)))):
s49 := []p128_T2{(p128_T2{uint64(18446744073709551614), p128_T1(-265376781)}), (p128_T2{uint64(18446744073709551615), p128_T1(0o2)}), any(p128_T2((p128_T2{F0: uint64(1)}))).(p128_T2), (p128_T2{F0: uint64(0x2)})}
_ = s49
s50 := s49[2:4]
_ = s50
out("128.23", s50, len(s50), cap(s50))
clear(s49[3:])
out("128.24", copy(s49[0:], s49[1:]))
out("128.25", s49, s50, len(s50), cap(s50))
s51 := append([]p128_T2(nil), s50...)
_ = s51
_ = s51
s52 := make([][]p128_T2, 3)
_ = s52
for i := range s52 {
s52[i] = append(s52[i], s49...)
s52[i][i] = (p128_T2{F0: uint64(9060324296033481292)})
}
out("128.26", s52)
}
m53 := map[float32]int{}
_ = m53
n54 := float32(math.NaN())
_ = n54
m53[n54] = 1
m53[n54] = 2
m53[0] = p128_G29[0]
m53[float32(math.Copysign(0, -1))]++
delete(m53, n54)
n55 := 0
_ = n55
for k, v := range m53 {
if k != k {
n55 += v
}
}
_, o56 := m53[n54]
_, _ = 0, o56
out("128.27", len(m53), n55, o56, m53[0])
a57 := [2]float32{n54, 1}
_ = a57
out("128.28", a57 == a57, any(a57) == any(a57), min(n54, 1), max(1, n54))
out("128.29", p128_G29, p128_G31)
}

// program 262
type p262_T1 struct {
	F0 string
	F1 bool
	F2 uint8
	F3 string
}

func p262_f2(a3 [1]int, a4 uint64) (r5 p262_T1) {
for v6 := uint8(0); v6 < 4; v6++ {
for v8, v9 := range string(cut(string(r5.F3 + r5.F0))) {
_, _ = v8, v9
if a3[a4%1] | v8 > int(0) * v8 {
v6 := string(string(cut(fmt.Sprint(int16(uint16(id[uint16](uint16(0o2))))))))
_ = v6
_ = v6
var v12 bool = r5.F1
_ = v12
} else if (r5.F1) {
v9 = v9
}
a4 = uint64(int8(id[uintptr](uintptr(18446744073709551615)) >> (id[int64](int64(3)) & 127)))
}
}
var v13 p262_T1 = r5
_ = v13
return
}

func p262_f14(a15 []int32, a16 p262_T1, a17 map[[2]uint8]string) p262_T1 {
x18 := []int{1, 2, 3}
_ = x18
ix18 := 0
_ = ix18
ix18, x18[ix18] = 1, 9
x18[0], x18[1], x18[2] = x18[2], x18[0], x18[1]
out("262.1", x18, ix18)
func() {
var f func()
defer func() { out("262.2", recover() != nil) }()
defer f()
out("262.3", f == nil)
}()
c19, c20 := make(chan int, 1), make(chan string, 1)
_, _ = c19, c20
var n21 chan int
_ = n21
select {
case n21 <- 1:
case x := <-c19:
out("262.4", x)
default:
out("262.5", "none")
}
for v22, v23 := range string([]byte(a16.F3)) {
out("262.6", v22, v23)
f27 := func(a25 float64, a26 [3]int16) int8 {
for v28, v29 := uint8(0), uint8(6); v28 < v29; v28, v29 = v28+1, v29-1 {
a25 = a25
a25, a26[v28%3] = a25, (a26[1] | int16(-22145)) & ^id[int16](int16(3))
}
a16.F2--
f31 := func() [4]bool {
a16.F0 += string([]byte(id[string]("")))
a16.F0 = string(cut(string(a16.F0)))
v23 = int32((a16.F2 - uint8(2)) * a16.F2)
return ([4]bool{})
}
v32 := f31()
_ = v32
_ = v32
out("262.7", v32)
return int8(len(string(cut(string(a16.F0 + a16.F3)))))
}
v33 := f27(float64((-id[float64](float64(0)) * float64(id[float64](float64(-7.75)) - float64(-7.75)))), ([3]int16{id[int16](int16(1)) + int16(0), id[int16](int16(-32768)) << (id[int16](int16(-32768)) & 63)}))
_ = v33
_ = v33
out("262.8", v33)
a16.F2--
}
return a16
}

func p262_f34(a35 p262_T1) (string, string) {
a35.F3 = a35.F3
v36 := p262_f14(([]int32{id[int32](int32(2147483646)) ^ int32(2147483646), id[int32](int32(-1152442453)) - int32(0o3), int32(0), int32(id[uint16](uint16(65534)))}), a35, (map[[2]uint8]string{[2]uint8{0, 1}: string(cut(string(a35.F3 + a35.F0))), [2]uint8{1, 5}: tr("262.9", a35.F0)}))
_ = v36
_ = v36
out("262.10", v36)
v36 = (p262_T1{F2: max(tr("262.11", id[uint8](uint8(0))), any(uint8(a35.F2)).(uint8), a35.F2 / 7), F0: string(rune(int32(id[uintptr](uintptr(0b10))))), F1: a35.F3 >= string(cut(fmt.Sprint(int(0o777777777777777777776)))), F3: string(rune(id[int32](int32(-2147483648)) << 31))})
var v37 *[2]bool = ptrto(([2]bool{}))
_ = v37
a35.F3 = tr("262.12", a35.F3)
return string(cut(string(v36.F0 + string([]rune(v36.F0))))), string(rune(65))
}

func p262_f38(a39 uint32)  {
try("262.13", func() {
defer func() { panic(fmt.Sprint((id[int](int(-9223372036854775808)) % 10 &^ int('K')), recover())) }()
panic(1)
})
a39 = (a39 - -id[uint32](uint32(4294967295))) ^ a39
a39 &= id[uint32](uint32(3)) << 32 >> (id[uint8](uint8(0)) | uint8(254))
g40 := 0
_ = g40
L41:
g40++
{
s42 := []int{5, 6, 7, 8}
_ = s42
out("262.16", s42[tr("262.14", 0):2+1], append(s42[:1:1+1], tr("262.15", 0)))
func() {
c := make(chan int)
_ = c
go func() {
defer close(c)
defer func() { out("262.17", recover()) }()
runtime.Goexit()
out("262.18")
}()
<-c
}()
}
if g40 < 4 {
goto L41
}
out("262.25", tr("262.19", 0) + tr("262.20", 0)*tr("262.21", 2), tr("262.22", 0) - (tr("262.23", 1) - tr("262.24", 0)))
}

var p262_G43 int = int(-93)

func p262_main() {
p262_G43 = (([...]int{p262_G43, p262_G43, p262_G43}[uint(p262_G43)%3] - p262_G43) & p262_G43)
c44 := make(chan int, 3)
_ = c44
c44 <- 1; c44 <- 2; c44 <- 3
out("262.26", <-c44*100 + <-c44*10 + <-c44)
out("262.27", p262_G43)
try("262.29", func() {
var k func(int) bool
for i := range func(y func(int) bool) { k = y; y(1) } {
out("262.28", i)
}
k(3)
})
out("262.30", p262_G43)
try("262.33", func() {
for i := range seq("262.31", 3) {
for j := range seq("262.32", 3) {
if j == 1 { panic(fmt.Sprint(i, j)) }
}
}
})
out("262.34", p262_G43)
p262_G43 >>= id[uint8](uint8(0xff))
p262_G43, p262_G43 = p262_G43, p262_G43
out("262.35", p262_G43)
}

// program 311
type p311_T1 uint

type p311_T2 uintptr

type p311_T3 int8

func p311_f4(a5 int32, a6 p311_T2) string {
switch (string(func(s7 string, n uint) string { return s7[n%uint(len(s7)+1):] }(string(cut(string((id[string]("\x00\n\U0001F600") + "bc")))), uint(len(id[string]("\xe4\xb8xyz\xc3bc")))))) {
case "é":
fallthrough
default:
a6 = p311_T2(func() int16 { if p311_T2(740282359396993405) <= a6 { return id[int16](int16(-44)) + int16(-32768) }; return ^id[int16](int16(-25)) }())
switch {
case a6 >> 15 != a6 & a6:
}
}
v8 := uint8((uint8(a6) * (id[uint8](uint8(254)) >> (id[int8](int8(3)) & 127)) ^ uint8(2) & (id[uint8](uint8(0)) * uint8(0x3))))
_ = v8
_ = v8
return ""
}

func p311_f9(a10 uintptr, a11 p311_T1, a12 uintptr) (r13 p311_T1) {
a12, a11 = uintptr(id[int64](int64(672878502810971830)) << 15), [...]p311_T1{a11 &^ r13, id[p311_T1](p311_T1(2)) % 5, r13}[a12%3]
a12 = func() uintptr { if ((([4]int{0: int(-4037353373184305114)})) != (([4]int{int(-9223372036854775808), int(9223372036854775806)}))) { return a12 * a12 }; return a12 }()
r13, a12 = max(max(id[p311_T1](p311_T1(0)), p311_T1(2)), p311_T1(id[int](int(9223372036854775806)))), a12 &^ uintptr(id[int8](int8(1)))
{
if ((any(string(""))) != (any(p311_T1(a11)))) {
r13 = r13
goto L15
}
{
v16 := ([4]int{id[int](int(6629950463708303178)) * int(0x7fffffffffffffff) & (id[int](int(9223372036854775807)) ^ int(0))})
_ = v16
_ = v16
a10 = any(uintptr(a10)).(uintptr)
}
L15:
;
}
return r13 >> id[uint32](uint32(0o37777777777)) | a11
}

func p311_f17(a18 [1]uint) (r19 [][3]uint16) {
L22:
for v20, v21 := int(0), int(6); v20 < v21; v20, v21 = v20+1, v21-1 {
v23 := int8(int8(id[p311_T2](p311_T2(3)) & p311_T2(3)) + int8(id[p311_T3](p311_T3(-128)) & p311_T3(126)))
_ = v23
_ = v23
if (!((([1]uint32{uint32(691747788)})) == (([1]uint32{uint32(0)})))) {
switch {
case id[p311_T1](p311_T1(3)) <= p311_T1(66) || id[p311_T1](p311_T1(0)) == p311_T1(0):
case id[p311_T1](p311_T1(6137973437443938860)) != p311_T1(3) || !true:
case !(false && false):
default:
var v24 []float32 = ([]float32{float32(any(float32(float32(0.1))).(float32) + float32(id[float32](float32(-1e30)) - float32(0.1))), func() float32 { if !false { return float32(16777217) }; return float32((id[float32](float32(0.5)) / id[float32](float32(1e10)))) }(), float32((id[uint16](uint16(2)) & uint16(1)))})
_ = v24
}
if id[p311_T3](p311_T3(-128)) < p311_T3('~') && (true && false) {
if (!((any(([4]uint16)(([4]uint16{3: uint16(0x3)})))) != (any(([4]int8)(([4]int8{2: v23})))))) {
continue L22
}
} else if (true) {
try("311.1", func() {
defer func() { panic(fmt.Sprint(int(len(id[string](""))), recover())) }()
panic(1)
})
}
f25 := func() p311_T3 {
v23, v23 = v23, v23
v23, v23 = v23, v23
a18, v23 = ([1]uint{}), (v23 << 8) * (v23 + v23)
return id[p311_T3](p311_T3(0b0)) | p311_T3(126) + any(p311_T3(p311_T3(89))).(p311_T3)
}
v26 := f25()
_ = v26
_ = v26
out("311.2", v26)
v27 := f25()
_ = v27
_ = v27
out("311.3", v27)
}
}
var f28, g29 func(int) int
f28 = func(n int) int { if n <= 0 { return 6 }; return g29(n-1) + n }
g29 = func(n int) int { if n <= 0 { return 0 }; return f28(n-1) * 2 }
m30 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m30
out("311.4", f28(4), m30["sum"](1, 2, id[int](int(-3313309662372417515)) ^ int(2)), m30["n"](), m30["n"]([]int{1, 2}...), m30["x"] == nil)
var wg33 sync.WaitGroup
var mu35 sync.Mutex
a34 := 0
_ = a34
for i := range 5 {
wg33.Go(func() { mu35.Lock(); defer mu35.Unlock(); a34 += i })
}
wg33.Wait()
out("311.5", a34)
f38 := func(a36 [2]uintptr, a37 [3]int64) p311_T1 {
s39 := string(cut(string((string([]byte(id[string](""))) + string(cut(string(id[string]("é") + "bcbcbc\xff")))))))
_ = s39
b40 := []byte(s39)
_ = b40
for i := range b40 { b40[i] ^= 39 }
out("311.6", s39, string(b40), len([]rune(string(b40))), []rune(s39), string(b40) < s39)
for i, c := range string(b40) {
out("311.7", i, c, string(c), string(b40)[i])
}
b40 = append(b40, s39...)
out("311.8", b40, copy(b40, "zz"), string(b40[:min(len(b40), 3)]))
f44 := func(a42 p311_T1, a43 int32) p311_T2 {
var v45 [4][1]int = ([4][1]int{3: ([1]int{})})
_ = v45
try("311.10", func() {
x, y := int64(math.MinInt64), int64(-1)
_, _ = x, y
out("311.9", x / y, x % y, -x, x * y)
})
s46 := []int{5, 6, 7, 8}
_ = s46
out("311.13", s46[tr("311.11", 0):2+1], append(s46[:1:1+1], tr("311.12", 0)))
return func() p311_T2 { if v45[0][a42%1] > v45[1][0] { return (id[p311_T2](p311_T2(1)) | p311_T2('#')) }; return p311_T2(0) }()
}
v47 := f44(id[p311_T1](p311_T1(11951165179449812667)) >> tr("311.14", id[uint8](uint8(0))), int32(2))
_ = v47
_ = v47
out("311.15", v47)
v48 := f44(p311_f9(a36[v47%2] << id[uint32](uint32(4294967295)), id[p311_T1](p311_T1(11764201137575112242)) ^ p311_T1(1), (uintptr(0) &^ a36[0])), int32(-2147483648))
_ = v48
_ = v48
out("311.16", v48)
return tr("311.17", p311_T1(len(id[string](" "))))
}
v49 := f38(([2]uintptr{-id[uintptr](uintptr(0x3492f83c6d5798bf)), id[uintptr](uintptr(18446744073709551614)) ^ uintptr(18446744073709551615)}), ([3]int64{id[int64](int64(9223372036854775806)) + int64(9223372036854775806), id[int64](int64(24)) * int64(2)}))
_ = v49
_ = v49
out("311.18", v49)
return func() [][3]uint16 { if (any(p311_T2(p311_T2(18446744073709551615)))) == (any(p311_T1(p311_T1(0)))) { return r19 }; return ([][3]uint16)(nil) }()
}

func p311_f50(a51 []p311_T1, a52 uint32) (r53 p311_T2, r54 any) {
v55 := uint16((id[uint16](uint16(0x2)) % 16 * uint16(r53)))
_ = v55
_ = v55
a52 = uint32(1<<((id[uint](uint(0)) * uint(0) - uint(id[int8](int8(3))))&63))
return p311_T2((id[int](int(9205105506107120968)) << (id[int16](int16(0o1)) & 127))), any(p311_T1(p311_T1(v55)))
}

func p311_f56(a57 map[bool]int, a58 map[string]p311_T1, a59 []p311_T3) int8 {
switch ((((id[int64](int64(-7461803560207446858)) >> (id[int32](int32(-2147483648)) & 7)) + id[int64](int64(1)) &^ int64(-9223372036854775808)) & 3)) {
case 3:
const k60 = (1 + 1.1)
out("311.19", float32(k60), float64(k60), complex128(complex(k60, 1)), complex64(k60 + 2i), k60 < (0.1 * (0 % 2147483647)))
const (
K61 = iota*iota + 3
_
K62
K63
)
out("311.20", K61, K62, K63, fmt.Sprintf("%T", K62))
case 2, 1:
}
switch x64 := any(p311_T2(id[p311_T2](p311_T2(2)) * p311_T2(18446744073709551615))).(type) {
case p311_T2:
_ = x64
out("311.21", x64)
var f65, g66 func(int) int
f65 = func(n int) int { if n <= 0 { return 1 }; return g66(n-1) + n }
g66 = func(n int) int { if n <= 0 { return 0 }; return f65(n-1) * 2 }
m67 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m67
out("311.22", f65(1), m67["sum"](1, 2, (id[int](int(0)) >> (id[int64](int64(-9223372036854775808)) & 127))), m67["n"](), m67["n"]([]int{1, 2}...), m67["x"] == nil)
default:
out("311.23", fmt.Sprintf("%T", x64))
}
v68 := (map[[2]uint8]int8{[2]uint8{0, 0}: id[int8](int8(-128)) >> 7})
_ = v68
_ = v68
a57 = (map[bool]int{true: max((id[int](int(0)) << (id[uint32](uint32(0b11)) & 71)), int(9223372036854775806)), false: id[int](int(9223372036854775806)) & int(3) ^ int(id[int](int(0b0)))})
return v68[([2]uint8{uint8(0), uint8(0)})]
}

var p311_G69 p311_T2 = ^p311_T2(len(id[string]("\xc30\xff")))

var p311_G70 map[int]string = (map[int]string{})

var p311_G71 []int64 = ([]int64)(nil)

func p311_main() {
f74 := func() (r72 int, e73 error) {
defer out("311.24", r72)
r72 = max(r72 % (r72 | 1), int(id[p311_T3](p311_T3(1))))
return int(id[uint32](uint32(3)) + uint32(0o2)), nil
}
v75, v76 := f74()
_, _ = v75, v76
out("311.25", v75, v76)
p311_G71 = ([]int64{int64(id[int64](int64(3414624292277388600)) - int64(-9223372036854775808))})
try("311.26", func() {
var x any = func() any { if true { return any(([2]int)(([2]int{int(-64)}))) }; return any(([1]int16)(([1]int16{}))) }()
_ = x.(fmt.Stringer)
})
out("311.27", p311_G69, p311_G71, p311_G70)
p311_G69 = p311_G69
out("311.28", p311_G69, p311_G71, p311_G70)
x77 := uint16((id[uint16](uint16(0x9dae)) &^ uint16(2)))
_ = x77
for _, n := range []int{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("311.29", x77<<n, x77>>n, uint16(1)<<n - 1, ^x77>>n)
}
x78 := int16(int16(1<<(id[uint](uint(0))&7)))
_ = x78
for _, n := range []uint{0, 1, 7, 8, 31, 32, 63, 64, 65} {
out("311.30", x78<<n, x78>>n, int16(1)<<n - 1, ^x78>>n)
}
out("311.31", p311_G71, p311_G69, p311_G70)
}

// program 330
type p330_T1 struct {
	F0 int
	F1 [3]float32
	F2 int
}

func p330_f2() [1]bool {
return func() [1]bool { if true { return ([1]bool{}) }; return ([1]bool{false}) }()
}

type p330_P6[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p330_P6[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p330_P6[K, V]) Swap(f func(V) K, g func(K) V) p330_P6[K, V] { return p330_P6[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p330_P6[_, V]) Val() V { return p.v }

type p330_L7[T any] struct {
	next *p330_L7[T]
	val  T
}

func (l *p330_L7[T]) Push(x T) *p330_L7[T] { return &p330_L7[T]{l, x} }

func (l *p330_L7[T]) All() func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		i := 0
		for p := l; p != nil; p = p.next {
			if !yield(i, p.val) {
				return
			}
			i++
		}
	}
}

func p330_f3() any {
var v4 uint64 = ^(id[uint64](uint64(0b0)) + uint64(18446744073709551614)) ^ any(uint64(uint64(0))).(uint64) % 100
_ = v4
switch x5 := any(([3]int)(([3]int{}))).(type) {
case map[string][1]float64:
_ = x5
out("330.1", x5)
case int16, int:
out("330.2", x5)
v4 = v4 ^ (id[uint64](uint64(1)) & uint64(18446744073709551614)) + uint64(1<<(id[uint](uint(18446744073709551614)) >> id[uint32](uint32(4294967295))&63))
default:
out("330.3", fmt.Sprintf("%T", x5))
}
v4 = tr("330.4", v4) & uint64(int8(id[uint32](uint32(0o45))))
var p8 p330_P6[bool, p330_T1]
out("330.5", p8.Put(id[uint32](uint32(3043785848)) <= uint32(702497660), (p330_T1{F1: ([3]float32{0: float32(1.0000001)}), F2: int(-3609255927144841897)})), p8.Put((([1]int16{int16(-10331)})) != (([1]int16{int16(0)})), (p330_T1{int(-9223372036854775808), ([3]float32{float32(1.0000001), float32(3)}), int(-9223372036854775808)})))
out("330.6", p8, p8.Val(), strings.Contains(fmt.Sprintf("%T", p8), "["))
out("330.7", p8.Swap(func(a p330_T1) bool { return !(!false) }, func(a bool) p330_T1 { return (p330_T1{+id[int](int(0)), ([3]float32{float32(1e-3), float32(0.1), float32(1e-3)}), int(-9223372036854775808)}) }))
var l9 *p330_L7[p330_T1]
l9 = l9.Push((p330_T1{int(9223372036854775806), ([3]float32{float32(0), float32(0), float32(-2.25)}), int(2)}))
l9 = l9.Push((p330_T1{int(1), ([3]float32{float32(1), float32(-2.25), float32(1e10)}), int(-4497918446283811530)}))
l9 = l9.Push((p330_T1{int(9223372036854775807), ([3]float32{float32(3), float32(0.1), float32(1)}), int(0)}))
for v10, v11 := range l9.All() {
out("330.8", v10, v11)
v4 = v4 >> ((int16(3) | id[int16](int16(2)) >> id[uint](uint(18446744073709551614))) & 7)
}
p8q := p330_P6[bool, p330_P6[int, string]]{}
_ = p8q
p8q.v.Put(4, string(rune(19990)))
out("330.9", p8q.v.v, p8q.v.n, p8q)
return any(p330_T1((p330_T1{int(8361649061749003890), ([3]float32{float32(-1e30), float32(3)}), int(0x0)})))
}

func p330_f13(a14 p330_T1, a15 map[uint]p330_T1) (int, p330_T1) {
out("330.10", min(a14.F1[1]), max(a14.F1[1]))
z16 := complex(float32(-4), float32(-4))
_ = z16
z16 = z16*z16 + 7 - 3i
out("330.11", z16, real(z16), imag(z16), z16 == z16, -z16)
try("330.13", func() {
x := id[int64](int64(3)) &^ int64(-9223372036854775808)
_ = x
defer func() { out("330.12", x) }()
y := ^(^id[int64](int64(9223372036854775807))) & 1
_ = y
x %= y
})
try("330.16", func() {
for i := range seq("330.14", 3) {
for j := range seq("330.15", 3) {
if j == 1 { panic(fmt.Sprint(i, j)) }
}
}
})
a15 = (map[uint]p330_T1{38: (p330_T1{F1: ([3]float32{}), F2: a14.F0 &^ a14.F2}), 18: (p330_T1{int(id[uintptr](uintptr(0))), ([3]float32{a14.F1[1], float32(0.1), a14.F1[1]}), int(9223372036854775807) + a14.F0}), 19: a14})
a15 = a15
return int(len(id[string](""))) % (id[int](int(0x1)) | 1), a14
}

func p330_f17(a18 map[string]bool, a19 p330_T1) (uint64, p330_T1) {
a20 := [3]int{tr("330.17", 2), 2: tr("330.18", 2), 1: tr("330.19", 1)}
_ = a20
a20[tr("330.20", 0)], a20[tr("330.21", 1)] = tr("330.22", 0), tr("330.23", 2)
out("330.24", a20)
x21 := int64(id[int64](int64(-9223372036854775808)) / (id[int64](int64(9223372036854775806)) | 1))
_ = x21
for _, n := range []uint64{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("330.25", x21<<n, x21>>n, int64(1)<<n - 1, ^x21>>n)
}
try("330.27", func() {
var m map[string]int
out("330.26", m["a"], len(m))
m["a"] = a19.F2 ^ a19.F0 | a19.F2
})
a19.F0 = (int(id[uint32](uint32(3))) % (int(f2i(float64(1))) | 1)) >> (int16(id[int64](int64(9223372036854775807))) / 2 & 7)
var v22 [3]uint = ([3]uint{uint(2)})
_ = v22
return tr("330.28", [...]uint64{uint64(18446744073709551614), uint64(0x0)}[0]), (p330_T1{F0: a19.F0, F2: func() int { if true { return a19.F0 }; return a19.F2 }(), F1: ([3]float32{float32(0.1)})})
}

var p330_G23 p330_T1 = [...]p330_T1{(p330_T1{int(44), ([3]float32{float32(0.1)}), int(-29)}), (p330_T1{F2: int(3), F0: int(9223372036854775806)})}[1]

func p330_g24[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
	lo, hi = min(a, b), max(a, b)
	for _, x := range rest {
		if x < lo {
			lo = x
		} else if hi < x {
			hi = x
		}
		sum += x
	}
	switch any(sum).(type) {
	case string:
		sum += a
	case int8, uint8:
		sum += b + b
	}
	return
}

func p330_g35[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
	lo, hi = min(a, b), max(a, b)
	for _, x := range rest {
		if x < lo {
			lo = x
		} else if hi < x {
			hi = x
		}
		sum += x
	}
	switch any(sum).(type) {
	case string:
		sum += a
	case int8, uint8:
		sum += b + b
	}
	return
}

func p330_main() {
r25, r26, r27 := p330_g24(float64((id[float64](float64(1e10)) - float64(1e-3))), float64(id[int64](int64(0))), float64(0), float64(id[float64](float64(-1e30)) * float64(0.1)), -id[float64](float64(0.5)))
_, _, _ = r25, r26, r27
out("330.29", r25, r26, r27)
r28, r29, r30 := p330_g24(p330_G23.F0, p330_G23.F2 >> (id[int64](int64(2)) & 63), p330_G23.F0, (p330_G23.F2 + int(9223372036854775807)), p330_G23.F0 / 2)
_, _, _ = r28, r29, r30
out("330.30", r28, r29, r30)
s31 := []p330_T1{func() p330_T1 { if false { return (p330_T1{F2: p330_G23.F0, F0: p330_G23.F0}) }; return p330_G23 }(), (p330_T1{F0: int(3), F1: p330_G23.F1, F2: p330_G23.F0}), (p330_T1{p330_G23.F0, p330_G23.F1, int(-3364588386810402625)}), p330_G23, (p330_T1{F1: p330_G23.F1, F0: p330_G23.F2, F2: p330_G23.F2})}
_ = s31
s32 := s31[1:1]
_ = s32
out("330.31", s32, len(s32), cap(s32))
clear(s31[0:])
s32 = clip(append(clip(s32), s31...))
out("330.32", s31, s32, len(s32), cap(s32))
s33 := append([]p330_T1(nil), s32...)
_ = s33
_ = s33
s34 := make([][]p330_T1, 2)
_ = s34
for i := range s34 {
s34[i] = append(s34[i], s31...)
s34[i][i] = (p330_T1{F1: p330_G23.F1, F2: p330_G23.F2})
}
out("330.33", s34)
out("330.34", s31, p330_G23)
r36, r37, r38 := p330_g35(float32((p330_G23.F1[0] + p330_G23.F1[2])), p330_G23.F1[1])
_, _, _ = r36, r37, r38
out("330.35", r36, r37, r38)
r39, r40, r41 := p330_g35(p330_G23.F2, p330_G23.F0 / (-9223372036854775808), int(len(id[string](" "))), max(p330_G23.F2, p330_G23.F2), p330_G23.F0)
_, _, _ = r39, r40, r41
out("330.36", r39, r40, r41)
out("330.37", s31, p330_G23)
var v42 float64 = float64(int32(1<<(id[uint](uint(0)) & uint(18446744073709551614)&7)))
_ = v42
var f43, g44 func(int) int
f43 = func(n int) int { if n <= 0 { return 5 }; return g44(n-1) + n }
g44 = func(n int) int { if n <= 0 { return 0 }; return f43(n-1) * 2 }
m45 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m45
out("330.38", f43(4), m45["sum"](1, 2, p330_G23.F0 | int(3064975781103279392)), m45["n"](), m45["n"]([]int{1, 2}...), m45["x"] == nil)
g46 := 0
_ = g46
L47:
g46++
{
p330_G23.F2--
}
if g46 < 1 {
goto L47
}
out("330.39", p330_G23, s31, v42)
out("330.40", s31, p330_G23, v42)
}

// program 351
type p351_T1 struct {
	F0 [1]int64
	F1 uintptr
}

type p351_T2 struct {
	F0 bool
	F1 p351_T1
}

func p351_f3() float32 {
g4 := 0
_ = g4
L5:
g4++
{
}
if g4 < 2 {
goto L5
}
for v6 := int(0); v6 < 1; v6++ {
v8 := (p351_T1{([1]int64{}), (id[uintptr](uintptr(15864079170397349707)) ^ uintptr(0)) << (id[int32](int32(2147483647)) & 127)})
_ = v8
_ = v8
{
if (id[int32](int32(0o1)) >> (id[int8](int8(2)) & 127) >= int32(len(id[string]("\xc3  \n")))) {
v8.F0[0], v8.F0[0] = func() int64 { if false && false { return v8.F0[0] }; return v8.F0[uint(v6)%1] / 100 }(), min(id[int64](int64(3)) >> (v8.F0[uint(v6)%1] & 127), int64(-6187071235425242874) &^ v8.F0[uint(v6)%1])
goto L10
}
{
v11 := int64(v8.F0[uint(v6)%1] & v8.F0[0] & int64(len(id[string]("\t0"))) &^ int64(-4429546066096772371))
_ = v11
_ = v11
v8.F0[uint(v11)%1] = int64([...]int32{int32(v8.F0[0]), (id[int32](int32(0)) * int32(0x7fffffff))}[uint(v6)%2])
}
L10:
;
}
}
return float32(min(id[float32](float32(16777217)), float32(3)) / float32((id[float32](float32(0x1.8p1)) - float32(16777217))))
}

func p351_f12(a13 p351_T1, a14 []string, a15 []p351_T1) [3]string {
out("351.7", tr("351.1", true) && tr("351.2", true) || tr("351.3", true), tr("351.4", false) || (tr("351.5", true) && !tr("351.6", false)))
var v16 uint32
_ = v16
m17 := map[float64]int{}
_ = m17
n18 := float64(math.NaN())
_ = n18
m17[n18] = 1
m17[n18] = 2
m17[0] = int(9223372036854775806)
m17[float64(math.Copysign(0, -1))]++
delete(m17, n18)
n19 := 0
_ = n19
for k, v := range m17 {
if k != k {
n19 += v
}
}
_, o20 := m17[n18]
_, _ = 0, o20
out("351.9", len(m17), n19, o20, m17[0])
clear(m17)
out("351.10", len(m17))
a21 := [2]float64{n18, 1}
_ = a21
out("351.11", a21 == a21, any(a21) == any(a21), min(n18, 1), max(1, n18))
s22 := [][1]uint16{([1]uint16{uint16(0)}), ([1]uint16{uint16(3)}), ([1]uint16{}), ([1]uint16{uint16(1)})}
_ = s22
s23 := s22[2:4:4]
_ = s23
out("351.12", s23, len(s23), cap(s23))
out("351.13", copy(s22[1:], s22[4:]))
out("351.14", s22, s23, len(s23), cap(s23))
s24 := append([][1]uint16(nil), s23...)
_ = s24
_ = s24
s25 := make([][][1]uint16, 2)
_ = s25
for i := range s25 {
s25[i] = append(s25[i], s22...)
s25[i][i] = ([1]uint16{})
}
out("351.15", s25)
return ([3]string{})
}

var p351_G26 []int = ([]int)(nil)

func p351_g50[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
	lo, hi = min(a, b), max(a, b)
	for _, x := range rest {
		if x < lo {
			lo = x
		} else if hi < x {
			hi = x
		}
		sum += x
	}
	switch any(sum).(type) {
	case string:
		sum += a
	case int8, uint8:
		sum += b + b
	}
	return
}

func p351_main() {
v27 := ptrto(([2]int{}))
_ = v27
_ = v27
if (((p351_T1{F1: uintptr(12)})) != ((p351_T1{([1]int64{}), uintptr(13560454167700469114)}))) {
p351_G26, p351_G26 = p351_G26, p351_G26
v27 := (p351_T2{(float64(id[float64](float64(1e10)) * float64(0.1)) > float64(1)), (p351_T1{func() [1]int64 { if false { return ([1]int64{int64(9223372036854775807)}) }; return ([1]int64{}) }(), id[uintptr](uintptr(1)) + uintptr(0b1111111111111111111111111111111111111111111111111111111111111110)})})
_ = v27
_ = v27
} else {
const k29 = ((-(1e-5 + 1e-5)) + (620274196726 ^ 'a'))
out("351.16", float32(k29), float64(k29), complex128(complex(k29, 1)), complex64(k29 + 2i), k29 == ((0 - 10) - '~'))
v30 := string("\U0001F600ééé")
_ = v30
p31 := &v30
_ = p31
p32 := &p31
_ = p32
**p32 = string([]byte(v30))
out("351.17", v30, *p31)
*p32 = new(string)
out("351.18", p31 == &v30, *p31, *p31 == v30)
*p31, *p32 = string(rune(-1)), &v30
out("351.19", *p31, p31 == *p32)
}
for v33 := range v27 {
_ = v33
for v36 := int(0); v36 < 5; v36++ {
for v38, v39 := range "\xff0\x00\U0001F600" {
out("351.20", v38, v39)
if (((p351_T2{false, (p351_T1{F1: uintptr(0b10)})})) == ((p351_T2{true, (p351_T1{([1]int64{int64(9223372036854775807)}), uintptr(15140016700915374766)})}))) {
return
}
if (id[uint16](uint16(0x1)) &^ uint16(1) > (id[uint16](uint16(0xffff)) &^ uint16(13))) {
break
}
}
if !(!true) {
p351_G26, p351_G26 = p351_G26, p351_G26
(*v27)[0] &= ^v33
p351_G26 = ([]int{((*v27)[0] % 2)})
} else if (((p351_T2{F1: (p351_T1{([1]int64{int64(3)}), uintptr(0)}), F0: false})) != ((p351_T2{false, (p351_T1{F1: uintptr(18446744073709551614)})})) && v36 > int(-8534785948595348874)) {
p351_G26 = p351_G26
} else {
v33 /= int(9223372036854775807) - (v36 % ((*v27)[uint(v33)%2] | 1)) | 1
p351_G26 = ([]int{v33})
v41 := uint(uint(1<<(any(uint(uint(10566391829468074785))).(uint)&7)) << (func() int16 { if (false || false) { return id[int16](int16(2)) * int16(0x7ffe) }; return id[int16](int16(3)) + int16(3) }() & 7))
_ = v41
_ = v41
}
}
}
c42 := make(chan float64, 2)
_ = c42
c42 <- float64((id[float64](float64(1e-3)) * float64(-7.75)))
c42 <- float64(0x1.8p1)
out("351.21", len(c42), <-c42, <-c42)
var d43 <-chan float64 = c42
close(c42)
_, okd43 := <-d43
_, _ = 0, okd43
out("351.22", okd43)
for v44, v45 := range p351_G26 {
_, _ = v44, v45
c47, d48 := make(chan int), make(chan int)
_, _ = c47, d48
go func() { for i := range 3 { c47 <- i }; close(c47) }()
go func() { for x := range c47 { d48 <- x*x + 9 }; close(d48) }()
for x := range d48 {
out("351.23", x)
}
var v49 any = any(p351_T1((p351_T1{([1]int64{}), uintptr(28)})))
_ = v49
r51, r52, r53 := p351_g50(string([]rune(id[string]("世"))), string([]byte(id[string]("\x00"))), string(cut(fmt.Sprint(float32(16777217)))), string(cut(string(id[string]("xyz\U0001F600") + ""))))
_, _, _ = r51, r52, r53
out("351.24", r51, r52, r53)
r54, r55, r56 := p351_g50(float32(id[float32](float32(0x1.8p1)) + float32(-1e30)), float32(id[float32](float32(1e10)) - float32(3)), p351_f3())
_, _, _ = r54, r55, r56
out("351.25", r54, r55, r56)
}
out("351.26", p351_G26)
var wg59 sync.WaitGroup
a60 := make([]int, 3)
_ = a60
for i := range a60 {
wg59.Add(1)
go func() { defer wg59.Done(); a60[i] = i * 6 }()
}
wg59.Wait()
out("351.27", a60)
out("351.28", p351_G26)
f63 := func() (r61 float32, e62 error) {
defer func() { if x := recover(); x != nil { e62 = fmt.Errorf("r %v", x) } }()
defer func() { if x := recover(); x != nil { e62 = fmt.Errorf("r %v", x) } }()
if (((*v27)) == ((*v27)) && (false && false)) { panic(float32(float32(r61 * r61))) }
return -id[float32](float32(0.1)), nil
}
v64, v65 := f63()
_, _ = v64, v65
out("351.29", v64, v65)
out("351.30", p351_G26)
out("351.31", p351_G26)
}

// program 555
type p555_T1 int8

type p555_T2 struct {
	F0 int32
	F1 [4]float64
	F2 [2]bool
}

func p555_f3(a4 p555_T2, a5 [4]uint32) float64 {
a4.F2, a4.F2 = a4.F2, a4.F2
a4.F1[0] += [...]float64{float64(id[int](int(3))), float64(a4.F1[1] * a4.F1[3]), a4.F1[0]}[1]
a4.F0 -= a4.F0
return float64(a4.F1[2] - float64(a4.F1[2] - a4.F1[3]))
}

func p555_f6() int {
var v7 p555_T1 = p555_T1(+int8(len(id[string]("\n\n\xc3"))))
_ = v7
v7 += v7 | v7
return id[int](int(1)) &^ int(0) >> (id[int](int(3347480495097438613)) / 10 & 63)
}

func p555_f8(a9 float64) (p555_T1, p555_T1) {
const k10 = ((len("ab") | 2) * (10 & 312739625108))
out("555.1", int8(k10), uintptr(k10), int(k10), uint(k10))
x11 := uintptr(id[uintptr](uintptr(0x0)) >> 65)
_ = x11
out("555.2", x11, uint(x11), int16(uint(x11)), uint16(int16(uint(x11))))
out("555.3", float32(x11), float64(x11), float32(float64(x11)))
x12 := float64(x11) / 3
_ = x12
out("555.4", x12, float32(x12), float64(x12), int64(int32(f2i(float64(x12)))), uint8(f2i(float64(x12))))
return p555_T1(-7), p555_T1(-3)
}

type p555_A13 struct {
	X uint16
	Y float32
}

func (a p555_A13) Get(x uint16) uint16 {
	return uint16(len(string([]byte(id[string]("")))))
}

func (a *p555_A13) Set(x uint16) {
	a.X, a.Y = (a.X << 3), float32(1.0000001)
}

func (a p555_A13) Name() string { return fmt.Sprint("A", a.X) }

type p555_B14 struct {
	*p555_A13
	Z int
}

type p555_C15 struct {
	N string
	p555_B14
	X int8
}

type p555_I16 interface {
	Get(uint16) uint16
	Name() string
}

func p555_g22[T integer](x, y T, n int) T {
for v23, v24 := range string(cut(string(string([]byte(id[string]("é0"))) + string(cut(fmt.Sprint(int32(2147483646))))))) {
_, _ = v23, v24
v23--
}
x--
x -= y
return y
}

func p555_main() {
func() {
defer func() { out("555.5", recover()) }()
defer func() { func() { out("555.6", recover()) }() }()
panic(int(9223372036854775807))
}()
try("555.8", func() {
var x any = any(int64(int64(9223372036854775807)))
out("555.7", x.([1]uint64))
})
c17 := p555_C15{"n", p555_B14{&p555_A13{id[uint16](uint16(0x1)) >> 1, float32(id[float64](float64(-7.75)))}, 5}, 3}
_ = c17
g18 := c17.Get
_ = g18
h19 := c17.Set
_ = h19
c17.Set(uint16(2))
out("555.9", c17.p555_A13.X, c17.X, c17.Y, c17.Z, c17.Name())
out("555.10", g18(uint16(id[uint16](uint16(0)))))
h19(uint16(0x57))
out("555.11", c17.p555_A13.X, c17.Get(1))
var i20 p555_I16 = &c17
g18i := i20.Get
_ = g18i
c17.Set(id[uint16](uint16(67)) % (id[uint16](uint16(1)) | 1))
out("555.12", i20.Name(), i20.Get(2), g18i(2))
d21 := c17
_ = d21
d21.Y = min(id[float32](float32(1)), float32(1))
d21.Z++
out("555.13", c17.Y, d21.Y, c17.Z, d21.Z)
out("555.14", p555_A13.Get(p555_A13{uint16(id[uintptr](uintptr(0b1111111111111111111111111111111111111111111111111111111111111111))), float32(id[float64](float64(-2.25)))}, 3), (*p555_A13).Name(c17.p555_A13), p555_C15.Name(c17))
out("555.15", p555_g22((id[p555_T1](p555_T1(3)) ^ p555_T1(0)), id[p555_T1](p555_T1(2)) >> (id[int32](int32(2147483647)) & 7), p555_f6()))
out("555.16", p555_g22(+id[int64](int64(0)), func() int64 { if true { return int64(-3902223103625017435) }; return int64(9223372036854775806) }(), int(id[uint64](uint64(2)))))
out("555.17", p555_g22(id[uint8](uint8('K')), id[uint8](uint8(44)) / (id[uint8](uint8(2)) | 1), id[int](int(4062463174052971068)) + int(1)))
}

// program 590
type p590_T1 struct {
	F0 float64
	F1 string
	F2 string
}

func p590_f2(a3 int8, a4 [3]uint8) (r5 string) {
v6 := (p590_T1{-float64(id[float64](float64(-2.25)) - float64(3)), r5, string(cut(fmt.Sprint(max(id[float64](float64(1e10)), float64(-7.75)))))})
_ = v6
_ = v6
a4 = ([3]uint8{a4[2] >> 8, uint8(254) * a4[1] & a4[0]})
return
}

type p590_M12 int

func (m p590_M12) Val(x int) p590_M12 { return p590_M12(int(m)) }

func (m *p590_M12) Inc() *p590_M12 {
	*m += 3
	return m
}

func (m *p590_M12) Do(x int) { v := *m; { m := v; _ = m; *(&v) = p590_M12(int(m)) }; *m = v }

func (m p590_M12) String() string { return fmt.Sprintf("<%d>", int(m)) }

func p590_f7(a8 []int32, a9 p590_T1, a10 map[[2]uint8]uint64) (r11 p590_T1) {
m13 := p590_M12(id[int](int(3)) >> (id[int32](int32(2147483646)) & 127))
_ = m13
g14, h15 := m13.Val, m13.Inc
_, _ = g14, h15
var i16 any = m13
m13.Inc().Inc()
h15()
m13.Do(id[int](int(1)) % 7)
out("590.1", m13, g14(2), i16, i16 == any(m13), i16.(p590_M12).Val(1))
out("590.2", (*p590_M12).Inc(&m13) == &m13)
out("590.3", m13)
for _, f := range []func(int) p590_M12{m13.Val, m13.Val} {
m13++
out("590.4", f(1))
}
{
defer func(f func(int) p590_M12) { out("590.5", f(1)) }(m13.Val)
m13--
}
f20 := func() (r18 string, e19 error) {
defer func() { if x := recover(); x != nil { e19 = fmt.Errorf("r %v", x) } }()
defer func() { if x := recover(); x != nil { e19 = fmt.Errorf("r %v", x) } }()
if (!false || id[int](int(9223372036854775807)) < int(0o777777777777777777777)) { panic(string(string(cut(string(a9.F1 + a9.F2))))) }
return "\xff", nil
}
v21, v22 := f20()
_, _ = v21, v22
out("590.6", v21, v22)
const k23 = (65537 & 4611686018427387904)
out("590.7", uint64(k23), uint64((65537 & 4611686018427387904)), uint(k23), int64(k23), int(k23), float32(k23), float64(k23), complex64(complex(k23, 1)), complex128(k23 + 2i), k23 == 1000)
const v24 int = 280711679920
_ = v24
out("590.8", v24 / 3, v24 % 7, v24 >> 2, v24 &^ 5)
for v25 := range 2 {
_ = v25
var v27 *p590_T1 = &r11
_ = v27
}
for v28, v29 := range seq2[p590_T1]((p590_T1{F0: a9.F0, F2: a9.F1}), (p590_T1{F2: r11.F1, F0: a9.F0}), (p590_T1{r11.F0, "\xc3", a9.F1}), (p590_T1{F2: r11.F1, F0: a9.F0})) {
_, _ = v28, v29
for v31 := int(0); v31 < 5; v31++ {
switch x33 := any(bool(v29.F1 >= a9.F2)).(type) {
case bool:
_ = x33
out("590.9", x33)
case p590_T1:
_ = x33
out("590.10", x33)
m34 := map[int]uint8{40: +id[uint8](uint8(255)), 57: id[uint8](uint8(47)) | uint8(0o0)}
_ = m34
m34[17] *= id[uint8](uint8(0b11111110)) >> id[uint8](uint8(20))
m34[40]++
v35, v36 := m34[17]
_, _ = v35, v36
out("590.11", v35, v36)
out("590.12", len(m34))
out("590.13", m34)
n37 := 0
_ = n37
for k, v := range m34 {
_, _ = k, v
n37 += len(fmt.Sprint(k, v))
}
out("590.14", n37, len(m34))
case nil:
out("590.15", x33)
default:
out("590.16", fmt.Sprintf("%T", x33))
}
switch x38 := any(int64(max(id[int64](int64(9223372036854775807)), int64(-9223372036854775808), int64(9223372036854775807)))).(type) {
case p590_T1:
_ = x38
out("590.17", x38)
case nil:
out("590.18", x38)
default:
out("590.19", fmt.Sprintf("%T", x38))
}
v29.F2 += r11.F2
v29.F2 = string(cut(string(v29.F2)))
}
var v24 [2]string = ([2]string{})
_ = v24
try("590.20", func() {
c := make(chan int, 1)
_ = c
close(c)
c <- 1
})
}
return r11
}

func p590_f40(a41 []float32, a42 p590_T1, a43 map[[2]uint8]p590_T1)  {
var f44, g45 func(int) int
f44 = func(n int) int { if n <= 0 { return 3 }; return g45(n-1) + n }
g45 = func(n int) int { if n <= 0 { return 7 }; return f44(n-1) * 2 }
m46 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m46
out("590.21", f44(0), m46["sum"](1, 2, int(16)), m46["n"](), m46["n"]([]int{1, 2}...), m46["x"] == nil)
c47, c48 := make(chan int, 1), make(chan string, 1)
_, _ = c47, c48
var n49 chan int
_ = n49
m50 := map[string]int{}
_ = m50
x51 := []int{0, 0}
_ = x51
c47 <- 5
select {
case m50[tr("590.22", "k")] = <-c47:
}
c47 <- 6
select {
case x51[1] = <-c47:
}
out("590.23", m50, x51)
}

var p590_G52 []p590_T1 = ([]p590_T1)(nil)

var p590_G53 p590_T1 = (p590_T1{float64(id[float64](float64(1.0000001)) - float64(1e-3)), string(rune(id[int32](int32(1)))), string(rune(65))})

func p590_main() {
type T54 struct {
A uint
B int64
C struct{ D, E int8 }
}
l55 := T54{A: uint(1<<(id[uint](uint(0))&7)), B: min(id[int64](int64(3)), int64(-9223372036854775808), int64(id[uint](uint(1899669491822485532))))}
_ = l55
l56 := l55
_ = l56
l56.C.D, l56.C.E = 5, l56.C.D
out("590.24", l55 == l56, l55, l56, fmt.Sprintf("%T %+v", l55, l56))
l55n := struct{ A uint; B []int64 }{id[uint](uint(1)) * uint(1), []int64{id[int64](int64(3)) | int64(-2899569324602378508)}}
_ = l55n
out("590.25", l55n)
l56p := [...]*T54{&l55, {}, nil}
_ = l56p
l56p[0].C.E = 9
out("590.26", l55.C, *l56p[1] == T54{}, l56p[2] == nil)
l56m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l56m
out("590.27", l56m)
var v57 *int = ptrto(int(int(9223372036854775806)))
_ = v57
out("590.28", p590_G52, p590_G53)
out("590.29", min(min(id[float32](float32(-2.25)), float32(0.5)), float32(p590_G53.F0), -id[float32](float32(0.1))), max(min(id[float32](float32(-2.25)), float32(0.5)), float32(p590_G53.F0), -id[float32](float32(0.1))))
z58 := complex(float32(-5), float32(4))
_ = z58
z58 = z58*z58 + 4 - 3i
out("590.30", z58, real(z58), imag(z58), z58 == z58, -z58)
c59, c60 := make(chan int, 1), make(chan string, 1)
_, _ = c59, c60
var n61 chan int
_ = n61
m62 := map[string]int{}
_ = m62
x63 := []int{0, 0}
_ = x63
c59 <- 5
select {
case m62[tr("590.31", "k")] = <-c59:
}
c59 <- 6
select {
case x63[1] = <-c59:
}
out("590.32", m62, x63)
for v64, v65 := range "bca\u00e9" {
out("590.33", v64, v65)
p590_G53.F2 = "a"
}
out("590.34", min(float32(id[float32](float32(1e10)) + float32(1e10)), -id[float32](float32(0x1.8p1)), float32(id[float32](float32(-1e30)) + float32(16777217)), func() float32 { if false { return float32(1.0000001) }; return float32(0.1) }()), max(float32(id[float32](float32(1e10)) + float32(1e10)), -id[float32](float32(0x1.8p1)), float32(id[float32](float32(-1e30)) + float32(16777217)), func() float32 { if false { return float32(1.0000001) }; return float32(0.1) }()))
z67 := complex(float64(2), float64(0))
_ = z67
z67 = z67*z67 + 7 - 3i
out("590.35", z67, real(z67), imag(z67), z67 == z67, -z67)
v68 := int32(int32(1<<(uint(len(p590_G53.F2))&63)))
_ = v68
p69 := &v68
_ = p69
p70 := &p69
_ = p70
**p70 = v68
out("590.36", v68, *p69)
*p70 = new(int32)
out("590.37", p69 == &v68, *p69, *p69 == v68)
*p69, *p70 = int32(f2i(float64(0.1))), &v68
out("590.38", *p69, p69 == *p70)
var fs71 []func() int
for i72 := range seq("590.39", 3) {
fs71 = append(fs71, func() int { i72 += 7; return i72 })
}
for n, f := range fs71 {
out("590.40", n, f(), f())
}
out("590.41", v68, p590_G53, p590_G52)
try("590.42", func() {
var x any = any(uint8(uint8(0)))
_ = x.(fmt.Stringer)
})
v73 := v57
_ = v73
_ = v73
out("590.43", v68, p590_G52, p590_G53)
out("590.44", p590_G52, p590_G53, v68)
}

// program 642
type p642_T1 struct {
	F0 [3]bool
	F1 [1]int
	F2 int8
	F3 int
}

type p642_T2 struct {
	F0 uint64
}

func p642_f3() p642_T1 {
return (p642_T1{F1: ([1]int{int(-20)}), F0: ([3]bool{true, false}), F3: id[int](int(-9223372036854775808)) - int(-9223372036854775808), F2: id[int8](int8(-128)) ^ int8(2)})
}

type p642_P8[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p642_P8[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p642_P8[K, V]) Swap(f func(V) K, g func(K) V) p642_P8[K, V] { return p642_P8[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p642_P8[_, V]) Val() V { return p.v }

type p642_L9[T any] struct {
	next *p642_L9[T]
	val  T
}

func (l *p642_L9[T]) Push(x T) *p642_L9[T] { return &p642_L9[T]{l, x} }

func (l *p642_L9[T]) All() func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		i := 0
		for p := l; p != nil; p = p.next {
			if !yield(i, p.val) {
				return
			}
			i++
		}
	}
}

func p642_f4(a5 map[int][3]float64)  {
out("642.7", tr("642.1", true) && tr("642.2", false) || tr("642.3", true), tr("642.4", false) || (tr("642.5", true) && !tr("642.6", true)))
x6 := uint32(uint32(id[int8](int8(-21))) & (id[uint32](uint32(3)) / 3))
_ = x6
out("642.8", x6, int8(x6), uint(int8(x6)), int32(uint(int8(x6))))
out("642.9", float32(x6), float64(x6), float32(float64(x6)))
x7 := float64(x6) / 3
_ = x7
out("642.10", x7, float32(x7), float64(x7), int64(int8(f2i(float64(x7)))), uint8(f2i(float64(x7))))
var p10 p642_P8[string, float64]
out("642.11", p10.Put("", float64(id[uint16](uint16(1)))), p10.Put(string(func(s12 string, n uint) string { return s12[n%uint(len(s12)+1):] }("0", id[uint](uint(18446744073709551614)))), float64(id[int64](int64(-4487561530927713741)))))
out("642.12", p10, p10.Val(), strings.Contains(fmt.Sprintf("%T", p10), "["))
out("642.13", p10.Swap(func(a float64) string { return "\xff\t\xe4\xb8\xc3" }, func(a string) float64 { return float64((float64(id[float64](float64(-7.75)) - float64(3)) - float64(id[int16](int16(-32768))))) }))
var l11 *p642_L9[float64]
l11 = l11.Push(float64(id[float64](float64(1e10)) / id[float64](float64(1e-3))))
l11 = l11.Push(func() float64 { if false { return float64(1e10) }; return float64(3) }())
l11 = l11.Push(float64(0x1.8p1))
for v13, v14 := range l11.All() {
out("642.14", v13, v14)
if (((p642_T1{F1: ([1]int{}), F3: v13})) == ((p642_T1{F2: int8(-48), F1: ([1]int{}), F0: ([3]bool{0: true})}))) {
return
}
}
p10q := p642_P8[string, p642_P8[int, string]]{}
_ = p10q
p10q.v.Put(4, "\x000\t")
out("642.15", p10q.v.v, p10q.v.n, p10q)
c16 := make(chan int, 3)
_ = c16
c16 <- 1; c16 <- 2; c16 <- 3
out("642.16", <-c16*100 + <-c16*10 + <-c16)
}

func p642_main() {
p642_f4((map[int][3]float64{45: ([3]float64{2: float64(3)})}))
x17 := int([...]int{tr("642.17", id[int](int(1))), func() int { if false { return int(7069778130762787795) }; return int(0) }()}[0])
_ = x17
out("642.18", x17, int32(x17), int8(int32(x17)), int64(int8(int32(x17))))
out("642.19", float32(x17), float64(x17), float32(float64(x17)))
x18 := float32(x17) / 3
_ = x18
out("642.20", x18, float32(x18), float64(x18), int64(int16(f2i(float64(x18)))), uint8(f2i(float64(x18))))
func() {
defer func() { out("642.21", recover()) }()
defer recover()
defer panic(id[int](int(1)) << 63)
}()
var wg21 sync.WaitGroup
var mu23 sync.Mutex
a22 := 0
_ = a22
for i := range 4 {
wg21.Go(func() { mu23.Lock(); defer mu23.Unlock(); a22 += i })
}
wg21.Wait()
out("642.22", a22)
a24 := [3]int{tr("642.23", 1), 2: tr("642.24", 2), 1: tr("642.25", 0)}
_ = a24
a24[tr("642.26", 0)], a24[tr("642.27", 2)] = tr("642.28", 2), tr("642.29", 1)
out("642.30", a24)
x25 := uint8(id[uint8](uint8(3)) - uint8(0o377))
_ = x25
for _, n := range []uint8{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("642.31", x25<<n, x25>>n, uint8(1)<<n - 1, ^x25>>n)
}
}

// program 647
type p647_T1 uint8

type p647_T2 struct {
	F0 int
	F1 int
	F2 int
}

type p647_T3 struct {
	F0 uint16
}

func p647_f4() bool {
var v5 string = string(rune(19990))
_ = v5
return !(id[int](int(-9223372036854775808)) < int(-44))
}

func p647_f6(a7 [3]int32, a8 [3]int) p647_T3 {
v9 := p647_T1(id[p647_T1](p647_T1(41)) << (id[uint8](uint8(60)) % (id[uint8](uint8(0b0)) | 1)) + [...]p647_T1{p647_T1(91), p647_T1(3), p647_T1(0)}[2] % 10)
_ = v9
_ = v9
a8 = a8
a7[2] /= a7[v9%3] ^ a7[v9%3] | 1
var v10 p647_T2 = (p647_T2{F0: a8[v9%3] - a8[2], F2: ^id[int](int(-88)), F1: a8[2] / 10 * (a8[0] | a8[1])})
_ = v10
for v11, v12 := range a7 {
_, _ = v11, v12
a7[v9%3] = v12 * a7[uint(v12)%3]
}
return func() p647_T3 { if false && false { return (p647_T3{F0: uint16(1)}) }; return (p647_T3{uint16(3)}) }()
}

func p647_f14(a15 p647_T2, a16 string, a17 int) p647_T2 {
var v18 string = a16
_ = v18
v19 := string(v18)
_ = v19
_ = v19
for v20, v21 := range string(cut(string([...]string{v18, a16, v18}[uint(a17)%3] + string(rune(id[int32](int32(3))))))) {
_, _ = v20, v21
var v19 int16
_ = v19
}
return a15
}

func p647_f24(a25 any, a26 int) (r27 [2]int) {
for range func(yield func() bool) { for n30 := 0; n30 < 0 && yield(); n30++ { } } {
c32 := make(chan any)
_ = c32
go func() { defer func() { c32 <- recover() }(); var x []int; _ = x[2] }()
out("647.2", fmt.Sprint(<-c32))
var v34 p647_T3 = (p647_T3{F0: uint16(id[uint8](uint8(0)) ^ uint8(0b11111110))})
_ = v34
}
x35 := uint64((id[uint64](uint64(0xfffffffffffffffe)) * uint64(18446744073709551615)))
_ = x35
for _, n := range []int8{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("647.3", x35<<n, x35>>n, uint64(1)<<n - 1, ^x35>>n)
}
var f36, g37 func(int) int
f36 = func(n int) int { if n <= 0 { return 8 }; return g37(n-1) + n }
g37 = func(n int) int { if n <= 0 { return 9 }; return f36(n-1) * 2 }
m38 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m38
out("647.4", f36(4), m38["sum"](1, 2, r27[1]), m38["n"](), m38["n"]([]int{1, 2}...), m38["x"] == nil)
type T39 struct {
A int
B p647_T3
C struct{ D, E int8 }
}
l40 := T39{A: (a26 % (r27[uint(a26)%2] | 1)), B: (p647_T3{F0: uint16(1)})}
_ = l40
l41 := l40
_ = l41
l41.C.D, l41.C.E = 5, l41.C.D
out("647.5", l40 == l41, l40, l41, fmt.Sprintf("%T %+v", l40, l41))
l40n := struct{ A int; B []p647_T3 }{a26, []p647_T3{(p647_T3{uint16(2)})}}
_ = l40n
out("647.6", l40n)
l41p := [...]*T39{&l40, {}, nil}
_ = l41p
l41p[0].C.E = 9
out("647.7", l40.C, *l41p[1] == T39{}, l41p[2] == nil)
l41m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l41m
out("647.8", l41m)
var f42, g43 func(int) int
f42 = func(n int) int { if n <= 0 { return 1 }; return g43(n-1) + n }
g43 = func(n int) int { if n <= 0 { return 3 }; return f42(n-1) * 2 }
m44 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m44
out("647.9", f42(6), m44["sum"](1, 2, min(id[int](int(-9223372036854775808)), a26, (a26 << 3))), m44["n"](), m44["n"]([]int{1, 2}...), m44["x"] == nil)
return
}

func p647_main() {
x45 := uint64(id[uint64](uint64(9127623777158081572)) & uint64(3) / (uint64(id[int8](int8(0o177))) | 1))
_ = x45
out("647.10", x45, uint16(x45), uint32(uint16(x45)), int(uint32(uint16(x45))))
out("647.11", float32(x45), float64(x45), float32(float64(x45)))
x46 := float32(x45) / 3
_ = x46
out("647.12", x46, float32(x46), float64(x46), int64(int8(f2i(float64(x46)))), uint8(f2i(float64(x46))))
v47 := string(string(cut(string(string(rune(id[int32](int32(1)))) + string([]byte(id[string]("bc\xffé\t")))))))
_ = v47
p48 := &v47
_ = p48
p49 := &p48
_ = p49
**p49 = string(cut(fmt.Sprint(uint(':'))))
out("647.13", v47, *p48)
*p49 = new(string)
out("647.14", p48 == &v47, *p48, *p48 == v47)
*p48, *p49 = v47, &v47
out("647.15", *p48, p48 == *p49)
var fs50 []func() int
for i51 := 0; i51 < 4; i51++ {
fs50 = append(fs50, func() int { i51 += 3; return i51 })
if i51 == 1 { i51++; continue }
}
for n, f := range fs50 {
out("647.16", n, f(), f())
}
out("647.17", v47)
out("647.18", v47)
}

// program 725
type p725_T1 struct {
	F0 int8
	F1 float64
	F2 uint
}

type p725_T2 uint

type p725_T3 uint

func p725_f4() p725_T2 {
{
if ((id[int](int(9223372036854775807)) + int(0) == int(id[uint](uint(0))))) {
goto L6
}
{
v7 := ([4]uint{1: uint(0o1777777777777777777776)})
_ = v7
_ = v7
}
L6:
;
}
for v8, v9 := range string(cut(string(string(cut(string(id[string]("bca\"\t") + "é"))) + string(func(s10 string, n uint) string { return s10[n%uint(len(s10)+1):] }("\u00e9", id[uint](uint(0b11))))))) {
_, _ = v8, v9
v9 = (^id[int32](int32(2147483646)) << (id[int64](int64(9223372036854775807)) & 127))
if (!(!false)) {
break
}
}
return min(id[p725_T2](p725_T2(0b1)) >> (id[int8](int8(2)) & 63), min(id[p725_T2](p725_T2(18446744073709551614)), p725_T2(1), max(id[p725_T2](p725_T2(18446744073709551614)), p725_T2(3), [...]p725_T2{p725_T2(36), p725_T2(2), p725_T2(0)}[0])))
}

func p725_f12() p725_T3 {
var v13 int
_ = v13
return p725_T3(len(string([]byte(id[string]("")))))
}

func p725_g18[T integer](x, y T, n int) T {
x = y
y = min(T(len(id[string]("bc"))), x ^ x) & (x & x | (x ^ y))
n = (n % 1)
return T(id[uint8](uint8(0x1)) % (id[uint8](uint8(255)) | 1)) << 31
}

func p725_va19(k int, xs ...p725_T1) (int, bool, []p725_T1) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p725_f14(a15 p725_T1, a16 p725_T2, a17 float32) (float32, float64) {
out("725.1", p725_g18(id[uintptr](uintptr(0)), id[uintptr](uintptr(18446744073709551614)) << (id[uint8](uint8(0x0)) & 71), id[int](int(9223372036854775806)) / (id[int](int(9223372036854775807)) | 1)))
out("725.2", p725_g18[uint8](id[uint8](uint8(0b1)) &^ uint8(0xfe), uint8(73), id[int](int(0)) % (id[int](int(1)) | 1)))
out("725.3", p725_g18[p725_T3](p725_T3(id[int64](int64(-7834120958726693698))), p725_T3(67), ^id[int](int(0o3))))
s20 := []p725_T1{(p725_T1{F1: a15.F1, F0: a15.F0, F2: a15.F2}), (p725_T1{F2: a15.F2})}
_ = s20
a21, b22, c23 := p725_va19(1, s20...)
_, _, _ = a21, b22, c23
out("725.4", a21, b22, c23, s20)
a21, b22, _ = p725_va19(1)
out("725.5", a21, b22)
a21, b22, c23 = p725_va19(0, (p725_T1{F0: a15.F0, F2: a15.F2, F1: a15.F1}))
out("725.6", a21, b22, c23)
out(fmt.Sprint(p725_va19(1, nil...)))
return float32(id[int64](int64(0o0)) + int64(9223372036854775806)), float64(-a15.F1 * a15.F1)
}

var p725_G24 p725_T1 = func() p725_T1 { if any(bool(true)).(bool) { return (p725_T1{int8(0), float64(-7.75), uint(0o2)}) }; return (p725_T1{F1: float64(0.5), F0: int8(127)}) }()

func p725_main() {
{
if (((any(uint8(uint8(0)))) != (any(p725_T3(p725_T3(3)))))) {
p725_G24.F2 = p725_G24.F2 + p725_G24.F2
goto L26
}
{
var v27 []float64 = ([]float64{float64(float64(p725_G24.F1 / p725_G24.F1) * p725_G24.F1)})
_ = v27
v28 := ([2]p725_T1{})
_ = v28
_ = v28
}
L26:
out("725.7")
}
v29 := (map[uint64]float32{29: float32(1), 40: float32(1.0000001), 32: float32(float32(id[float32](float32(1e-3)) + float32(-2.25)) * float32(id[uintptr](uintptr(18446744073709551614))))})
_ = v29
_ = v29
out("725.8", p725_G24, v29)
m30 := map[[2]uint8]p725_T1{[2]uint8{0, 5}: (p725_T1{F2: uint(1), F0: p725_G24.F0}), [2]uint8{1, 3}: (p725_T1{p725_G24.F0, p725_G24.F1, p725_G24.F2})}
_ = m30
v31, v32 := m30[[2]uint8{2, 1}]
_, _ = v31, v32
out("725.9", v31, v32)
m30[[2]uint8{1, 3}] = (p725_T1{F2: v31.F2 - v31.F2, F1: p725_G24.F1, F0: p725_G24.F0 >> (id[uint16](uint16(0b100111)) & 71)})
v33, v34 := m30[[2]uint8{2, 1}]
_, _ = v33, v34
out("725.10", v33, v34)
out("725.11", len(m30))
n35 := 0
_ = n35
for k, v := range m30 {
_, _ = k, v
n35 += len(fmt.Sprint(k, v))
}
out("725.12", n35, len(m30))
for v36, v37 := range string(cut(string(string(cut(string(id[string]("0\t") + "a\u00e9\n\t"))) + tr("725.13", id[string]("\U0001F600\u00e9世 "))))) {
out("725.14", v36, v37)
s39 := string(rune(-1))
_ = s39
b40 := []byte(s39)
_ = b40
for i := range b40 { b40[i] ^= 179 }
out("725.15", s39, string(b40), len([]rune(string(b40))), []rune(s39), string(b40) < s39)
for i, c := range string(b40) {
out("725.16", i, c, string(c), string(b40)[i])
}
var sb41 strings.Builder
for i := 3; i > 0; i-- { fmt.Fprintf(&sb41, "%d,", i) }
out("725.17", sb41.String())
}
x42 := uint8(id[uint8](uint8(0)))
_ = x42
for _, n := range []uint8{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("725.18", x42<<n, x42>>n, uint8(1)<<n - 1, ^x42>>n)
}
if ("\u00e9" > any(string("")).(string)) {
for v43, v44 := range string(cut(string(string(cut(string(id[string]("é世") + "\xc3"))) + "\xe4\xb8\u00e9\t"))) {
out("725.19", v43, v44)
try("725.21", func() {
var x, y any = struct{ a any }{[]int{}}, nil
out("725.20", x == y)
})
}
}
x46 := []int{1, 2, 3}
_ = x46
ix46 := 0
_ = ix46
ix46, x46[ix46] = 1, 9
x46[0], x46[1], x46[2] = x46[2], x46[0], x46[1]
out("725.22", x46, ix46)
var v47 p725_T1 = (p725_T1{F0: p725_G24.F0, F2: v33.F2})
_ = v47
out("725.23", p725_G24, v47, v29, v34, v32, v31)
}

// program 784
type p784_T1 uint

type p784_T2 float64

func p784_f3(a4 float32, a5 p784_T2) bool {
L8:
for v6, v7 := range string(cut(string(string(cut(string(id[string]("\n0") + "世"))) + string(rune(id[int32](int32(0))))))) {
_, _ = v6, v7
for v9, v10 := range " éxyz\xff" {
_, _ = v9, v10
if (false) {
continue L8
}
a5 *= max(p784_T2(id[p784_T2](p784_T2(0.5)) * p784_T2(1.0000001)), p784_T2(id[int64](int64(0))))
}
for v12 := range int32(0) {
_ = v12
for v14 := range uint8(5) {
_ = v14
v16 := p784_T1(func() p784_T1 { if !func() bool { if false { return false }; return false }() { return p784_T1(v14 % 100) }; return func() p784_T1 { if a5 == a5 { return id[p784_T1](p784_T1(4032033145837938674)) * p784_T1(0o47) }; return id[p784_T1](p784_T1(0)) >> id[uint64](uint64(9105557813495237247)) }() }())
_ = v16
_ = v16
var v18 string = string(func(s17 string, n uint) string { return s17[n%uint(len(s17)+1):] }(string(rune(128512)), id[uint](uint(18446744073709551614)) % (id[uint](uint(0)) << (id[uint](uint(0o0)) & 71) | 1)))
_ = v18
v7 &= v12 >> id[uint](uint(2)) * (v12 | v7)
}
for v19 := range uint8(4) {
_ = v19
v21 := float64(float64(1))
_ = v21
_ = v21
v7 &= v12 >> (id[int64](int64(0x0)) & 7)
}
}
}
v22 := p784_T1(p784_T1(18446744073709551615))
_ = v22
_ = v22
w23 := 0
_ = w23
for {
w23++
if w23 > 2 {
break
}
for v25 := range int64(1) {
_ = v25
w27 := 0
_ = w27
for {
w27++
if w27 > 2 {
break
}
a4 = float32(float32(uint(w27)) + float32(float32(-7.75) + -id[float32](float32(1))))
v22 ^= any(p784_T1(v22)).(p784_T1)
if (p784_T2(a5 + p784_T2(1.0000001)) > p784_T2(a5 - p784_T2(1e10))) {
return !((any(p784_T1(v22))) == (any(uintptr(uintptr(18446744073709551614)))))
}
}
}
a5 = p784_T2(p784_T2(a5 + p784_T2(a5 * a5)) - a5)
}
v29 := !func() bool { if true || true { return func() bool { if true { return false }; return false }() }; return false && true }()
_ = v29
_ = v29
return v29 || v29
}

func p784_f30(a31 map[string]int, a32 p784_T1, a33 p784_T1) map[uintptr]int16 {
a31 = (map[string]int{"zz": int(id[int8](int8(1)) & int8(0))})
type T34 struct {
A float32
B uintptr
C struct{ D, E int8 }
}
l35 := T34{A: float32(id[float32](float32(-2.25)) / id[float32](float32(3))), B: (id[uintptr](uintptr(12988071038945592666)) | uintptr(0))}
_ = l35
l36 := l35
_ = l36
l36.C.D, l36.C.E = 5, l36.C.D
out("784.1", l35 == l36, l35, l36, fmt.Sprintf("%T %+v", l35, l36))
l35n := struct{ A float32; B []uintptr }{max(id[float32](float32(3)), float32(0.5)), []uintptr{uintptr(id[uint8](uint8(2)))}}
_ = l35n
out("784.2", l35n)
l36p := [...]*T34{&l35, {}, nil}
_ = l36p
l36p[0].C.E = 9
out("784.3", l35.C, *l36p[1] == T34{}, l36p[2] == nil)
l36m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l36m
out("784.4", l36m)
out("784.5", min(float32(id[float32](float32(16777217)) + float32(0x1.8p1)), float32(id[float32](float32(0)) + float32(1e-3)), -id[float32](float32(-2.25)), float32(id[float32](float32(-7.75)) - float32(1.0000001))), max(float32(id[float32](float32(16777217)) + float32(0x1.8p1)), float32(id[float32](float32(0)) + float32(1e-3)), -id[float32](float32(-2.25)), float32(id[float32](float32(-7.75)) - float32(1.0000001))))
z37 := complex(float32(0), float32(-2))
_ = z37
z37 = z37*z37 + 0 - 3i
out("784.6", z37, real(z37), imag(z37), z37 == z37, -z37)
a33 = ((a33 << (id[int16](int16(32766)) & 127) >> (id[int8](int8('~')) &^ int8('~') & 7)) & a32)
var v38 []p784_T1
_ = v38
return (map[uintptr]int16{4: id[int16](int16(-32768)) & int16(-32768)})
}

var p784_G39 p784_T1 = p784_T1(1<<(id[uint](uint(1)) & uint(0)&7))

func p784_main() {
s40 := string([]rune(any(string("\t\u00e9")).(string)))
_ = s40
b41 := []byte(s40)
_ = b41
for i := range b41 { b41[i] ^= 42 }
out("784.7", s40, string(b41), len([]rune(string(b41))), []rune(s40), string(b41) < s40)
for i, c := range string(b41) {
out("784.8", i, c, string(c), string(b41)[i])
}
var sb42 strings.Builder
for i := 3; i > 0; i-- { fmt.Fprintf(&sb42, "%d,", i) }
out("784.9", sb42.String())
p784_G39 /= p784_G39 | 1
out("784.10", p784_G39)
out("784.11", min(id[float64](float64(0.5))), max(id[float64](float64(0.5))))
z43 := complex(float64(0), float64(-8))
_ = z43
z43 = z43*z43 + 8 - 3i
out("784.12", z43, real(z43), imag(z43), z43 == z43, -z43)
out("784.13", p784_G39)
for v44, v45 := range seq2[p784_T1](p784_G39 &^ p784_G39) {
_, _ = v44, v45
for v44 = range int(5) {
v44 |= v44
func() {
defer func() { out("784.14", recover()); out("784.15", recover()) }()
defer func() { panic(fmt.Sprint("two ", v44 / 100)) }()
panic("one")
}()
}
}
out("784.16", p784_G39)
out("784.17", p784_G39)
}

// program 897
type p897_T1 uint16

type p897_T2 struct {
	F0 p897_T1
}

func p897_f3(a4 float32, a5 uintptr) [1]uint {
var v6 bool = !(!true && (((p897_T2{F0: p897_T1(1)})) != ((p897_T2{p897_T1(3)}))))
_ = v6
return ([1]uint{id[uint](uint(1)) >> (id[int16](int16(32767)) & 127)})
}

type p897_I8 interface{ Area(int) int }

type p897_A9 struct{ w, h int }

func (a p897_A9) Area(k int) int { return a.w*a.h + k }

type p897_B10 struct{ r []int }

func (b *p897_B10) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p897_F11 func(int) int

func (f p897_F11) Area(k int) int { return f(k) * 2 }

func p897_f7()  {
x12 := []p897_I8{p897_A9{0, 0}, &p897_B10{}, (*p897_B10)(nil), p897_F11(func(k int) int { return k + 7 }), nil}
_ = x12
for i, x13 := range x12 {
switch y := x13.(type) {
case nil:
out("897.1", i, y == nil)
case p897_A9:
y.w++
out("897.2", i, y.w, y.Area(1), x13.Area(1), x13 == p897_I8(p897_A9{1, 2}))
case *p897_B10:
out("897.3", i, y == nil, x13 == nil, y.Area(2), x13.Area(3), x13 == x13)
default:
out("897.4", i, x13.Area(4))
}
}
try("897.5", func() { out("897.6", x12[1] == x12[0]) })
_, o14 := any(p897_B10{}).(p897_I8)
_, _ = 0, o14
out("897.7", o14)
try("897.9", func() {
n := (int(f2i(float64(1e10))) << 32) % 3
_ = n
out("897.8", len(make([]int, n)))
})
}

type p897_P15[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p897_P15[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p897_P15[K, V]) Swap(f func(V) K, g func(K) V) p897_P15[K, V] { return p897_P15[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p897_P15[_, V]) Val() V { return p.v }

type p897_L16[T any] struct {
	next *p897_L16[T]
	val  T
}

func (l *p897_L16[T]) Push(x T) *p897_L16[T] { return &p897_L16[T]{l, x} }

func (l *p897_L16[T]) All() func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		i := 0
		for p := l; p != nil; p = p.next {
			if !yield(i, p.val) {
				return
			}
			i++
		}
	}
}

func p897_main() {
var p17 p897_P15[float64, p897_T1]
out("897.10", p17.Put(any(float64(float64(1.0000001))).(float64), id[p897_T1](p897_T1(2)) + p897_T1(1)), p17.Put(float64(id[float64](float64(1)) - float64(-7.75)), p897_T1(3)))
out("897.11", p17, p17.Val(), strings.Contains(fmt.Sprintf("%T", p17), "["))
out("897.12", p17.Swap(func(a p897_T1) float64 { return float64(3) }, func(a float64) p897_T1 { return (id[p897_T1](p897_T1(0b0)) | p897_T1(0b11)) * p897_T1(0b1101000010100111) }))
var l18 *p897_L16[p897_T1]
l18 = l18.Push(min(id[p897_T1](p897_T1(65535)), p897_T1(0b10)))
l18 = l18.Push(p897_T1(1<<(id[uint](uint(21))&7)))
for v19, v20 := range l18.All() {
out("897.13", v19, v20)
try("897.15", func() {
var p *struct{ a, b int }
if (v19) % 2 == 0 {
p = &struct{ a, b int }{1, 2}
}
out("897.14", p.b)
})
}
p17q := p897_P15[float64, p897_P15[int, string]]{}
_ = p17q
p17q.v.Put(4, string(func(s22 string, n uint) string { return s22[n%uint(len(s22)+1):] }("", id[uint](uint(73)))))
out("897.16", p17q.v.v, p17q.v.n, p17q)
for v23 := range int(4) {
_ = v23
for v25 := range int32(4) {
_ = v25
m27 := map[float64]int{}
_ = m27
n28 := float64(math.NaN())
_ = n28
m27[n28] = 1
m27[n28] = 2
m27[0] = (v23 - v23)
m27[float64(math.Copysign(0, -1))]++
delete(m27, n28)
n29 := 0
_ = n29
for k, v := range m27 {
if k != k {
n29 += v
}
}
_, o30 := m27[n28]
_, _ = 0, o30
out("897.17", len(m27), n29, o30, m27[0])
a31 := [2]float64{n28, 1}
_ = a31
out("897.18", a31 == a31, any(a31) == any(a31), min(n28, 1), max(1, n28))
}
L34:
for v32 := range seq("897.20", 4) {
_ = v32
defer out("897.19", v32)
if (false) {
break L34
}
}
}
try("897.22", func() {
x := []int{1, 2, 3}
_ = x
i := ((id[int](int(-9223372036854775808)) / ((id[int](int(9223372036854775806)) &^ int(9223372036854775806)) | 1))) % 5
_ = i
out("897.21", x[i])
})
m35 := map[float64]int{}
_ = m35
n36 := float64(math.NaN())
_ = n36
m35[n36] = 1
m35[n36] = 2
m35[0] = min(id[int](int(1)), int(-9223372036854775808))
m35[float64(math.Copysign(0, -1))]++
delete(m35, n36)
n37 := 0
_ = n37
for k, v := range m35 {
if k != k {
n37 += v
}
}
_, o38 := m35[n36]
_, _ = 0, o38
out("897.23", len(m35), n37, o38, m35[0])
clear(m35)
out("897.24", len(m35))
a39 := [2]float64{n36, 1}
_ = a39
out("897.25", a39 == a39, any(a39) == any(a39), min(n36, 1), max(1, n36))
s40 := string(cut(string(string([]rune(id[string]("\xed\xa0\x80\U0001F600\xed\xa0\x80"))) + string(func(s42 string, n uint) string { return s42[n%uint(len(s42)+1):] }("", id[uint](uint(2)))))))
_ = s40
b41 := []byte(s40)
_ = b41
for i := range b41 { b41[i] ^= 243 }
out("897.26", s40, string(b41), len([]rune(string(b41))), []rune(s40), string(b41) < s40)
for i, c := range string(b41) {
out("897.27", i, c, string(c), string(b41)[i])
}
b41 = append(b41, s40...)
out("897.28", b41, copy(b41, "zz"), string(b41[:min(len(b41), 3)]))
}

// program 960
type p960_T1 int64

type p960_T2 struct {
	F0 int32
	F1 p960_T1
}

type p960_T3 uint16

type p960_T4 uint32

func p960_f5(a6 int64) p960_T3 {
a6 = (a6 % (a6 | 1) - (int64(0) + a6)) % (int64(f2i(float64(1))) / (id[int64](int64(1)) & int64(1) | 1) | 1)
return p960_T3(len(string(cut(string(id[string]("") + "é")))))
}

func p960_f7(a8 p960_T2) (r9 int) {
v10 := a8
_ = v10
_ = v10
return [...]int{r9, r9 % (-9223372036854775808)}[uint(r9)%2]
}

func p960_f11() any {
if !(!false) {
v12 := string(string([]rune(string(cut(string((id[string]("éé\U0001F600\u00e9") + "a")))))))
_ = v12
p13 := &v12
_ = p13
p14 := &p13
_ = p14
**p14 = any(string(v12)).(string)
out("960.1", v12, *p13)
*p14 = new(string)
out("960.2", p13 == &v12, *p13, *p13 == v12)
*p13, *p14 = v12, &v12
out("960.3", *p13, p13 == *p14)
f17 := func() (r15 string, e16 error) {
defer func() { if x := recover(); x != nil { e16 = fmt.Errorf("r %v", x) } }()
defer out("960.4", r15)
r15 = v12
defer func() { r15 = r15 }()
if (r15 != "bca\xff") { panic(string("\x00a")) }
return string(cut(string("" + v12))), nil
}
v18, v19 := f17()
_, _ = v18, v19
out("960.5", v18, v19)
} else {
out("960.6", min(id[string](""), string([]rune(id[string]("a"))), "\xed\xa0\x80 xyz", string(cut(string(id[string]("\xed\xa0\x80é") + "bc\xe4\xb8世\t")))), max(id[string](""), string([]rune(id[string]("a"))), "\xed\xa0\x80 xyz", string(cut(string(id[string]("\xed\xa0\x80é") + "bc\xe4\xb8世\t")))))
z20 := complex(float64(-3), float64(0))
_ = z20
z20 = z20*z20 + 1 - 3i
out("960.7", z20, real(z20), imag(z20), z20 == z20, -z20)
for v21 := uint8(0); v21 < 2; v21++ {
v23 := uint(uint(p960_T4(id[int](int(0x1)))))
_ = v23
p24 := &v23
_ = p24
p25 := &p24
_ = p25
**p25 = uint(id[p960_T1](p960_T1(9223372036854775806)))
out("960.8", v23, *p24)
*p25 = new(uint)
out("960.9", p24 == &v23, *p24, *p24 == v23)
*p24, *p25 = uint(len(id[string]("xyz\u00e90"))), &v23
out("960.10", *p24, p24 == *p25)
try("960.12", func() {
x := []int{1, 2, 3}
_ = x
y := int(1<<(v23 >> (id[int8](int8(1)) & 7)&63))
_ = y
defer func() { out("960.11", x, y) }()
i := (int(1<<(v23 >> (id[int8](int8(1)) & 7)&63))) & 3
_ = i
y, x[i], x[0] = 7, 8, 9
})
}
}
try("960.14", func() {
x := [4]int{1, 2, 3, 4}
_ = x
p := &x
_ = p
i := (int(id[uint](uint(3))) & (id[int](int(2)) << 65)) % 6
_ = i
out("960.13", x[i])
})
for v26, v27 := range seq2[uintptr]() {
_, _ = v26, v27
defer out("960.15", v26)
if ((any(int(v26))) == (any(p960_T1(p960_T1(-9223372036854775808))))) {
continue
}
f29 := func(n int) func(a, b int) int { out("960.16", n); return func(a, b int) int { return n + a*b } }
_ = f29
out("960.21", f29(tr("960.17", 2))(tr("960.18", 0), f29(tr("960.19", 1))(1, tr("960.20", 0))))
for v30, v31 := range string(rune(19990)) {
out("960.22", v30, v31)
v27 = v27
f35 := func() (r33 int64, e34 error) {
for v36 := range 3 {
defer func() { out("960.23", v36, r33) }()
}
return int64(id[int8](int8(1))) - r33, nil
}
v37, v38 := f35()
_, _ = v37, v38
out("960.24", v37, v38)
}
}
return any(p960_T2((p960_T2{int32(2147483646), p960_T1(2015837985841610376)})))
}

var p960_G39 string = string(cut(string(string(rune(-1)) + string(cut(string(id[string]("") + ""))))))

type p960_I57 interface{ Area(int) int }

type p960_A58 struct{ w, h int }

func (a p960_A58) Area(k int) int { return a.w*a.h + k }

type p960_B59 struct{ r []int }

func (b *p960_B59) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p960_F60 func(int) int

func (f p960_F60) Area(k int) int { return f(k) * 2 }

func p960_g64[T integer](x, y T, n int) T {
v65 := (any(nil)) != (any(float32(float32((id[float32](float32(1e10)) + float32(0))))))
_ = v65
_ = v65
switch {
case v65:
case float32(0.5) < float32(id[float32](float32(1)) * float32(1.0000001)):
fallthrough
case !v65 && !true:
default:
n = n
if ((((any(int16(int16(32766)))) == (any(([3]int)(([3]int{int(9223372036854775806)}))))) == ((([3]uint64{uint64(2), uint64(3)})) != (([3]uint64{uint64(1), uint64(0), uint64(1)}))))) {
break
}
}
return y
}

func p960_main() {
out("960.25", min(float32((id[float32](float32(0x1.8p1)) * float32(16777217))), float32(id[float32](float32(0x1.8p1)) - float32(-1e30)), func() float32 { if false { return float32(0) }; return float32(1.0000001) }()), max(float32((id[float32](float32(0x1.8p1)) * float32(16777217))), float32(id[float32](float32(0x1.8p1)) - float32(-1e30)), func() float32 { if false { return float32(0) }; return float32(1.0000001) }()))
z40 := complex(float32(-1), float32(9))
_ = z40
z40 = z40*z40 + 9 - 3i
out("960.26", z40, real(z40), imag(z40), z40 == z40, -z40)
out("960.27", min(id[string]("axyza")), max(id[string]("axyza")))
z41 := complex(float64(-3), float64(6))
_ = z41
z41 = z41*z41 + 1 - 3i
out("960.28", z41, real(z41), imag(z41), z41 == z41, -z41)
m42 := map[float64]int{}
_ = m42
n43 := float64(math.NaN())
_ = n43
m42[n43] = 1
m42[n43] = 2
m42[0] = int(id[uint32](uint32(3)))
m42[float64(math.Copysign(0, -1))]++
delete(m42, n43)
n44 := 0
_ = n44
for k, v := range m42 {
if k != k {
n44 += v
}
}
_, o45 := m42[n43]
_, _ = 0, o45
out("960.29", len(m42), n44, o45, m42[0])
a46 := [2]float64{n43, 1}
_ = a46
out("960.30", a46 == a46, any(a46) == any(a46), min(n43, 1), max(1, n43))
out("960.31", min((id[uint64](uint64(2)) / (id[uint64](uint64(5857682509681480142)) | 1)), id[uint64](uint64(0)) | uint64(0)), max((id[uint64](uint64(2)) / (id[uint64](uint64(5857682509681480142)) | 1)), id[uint64](uint64(0)) | uint64(0)))
z47 := complex(float32(-8), float32(-6))
_ = z47
z47 = z47*z47 + 8 - 3i
out("960.32", z47, real(z47), imag(z47), z47 == z47, -z47)
p960_G39 = string(cut(fmt.Sprint(tr("960.33", max(id[int16](int16(-32768)), int16(32))))))
f49 := func(a48 p960_T2) uint32 {
out("960.34", min(float32(id[float32](float32(1e10)) + float32(1.0000001)), float32(id[float32](float32(-7.75)) * float32(0.1)), min(id[float32](float32(1.0000001)), float32(1e10)), float32(0.5)), max(float32(id[float32](float32(1e10)) + float32(1.0000001)), float32(id[float32](float32(-7.75)) * float32(0.1)), min(id[float32](float32(1.0000001)), float32(1e10)), float32(0.5)))
z50 := complex(float64(-9), float64(3))
_ = z50
z50 = z50*z50 + 5 - 3i
out("960.35", z50, real(z50), imag(z50), z50 == z50, -z50)
var f51, g52 func(int) int
f51 = func(n int) int { if n <= 0 { return 2 }; return g52(n-1) + n }
g52 = func(n int) int { if n <= 0 { return 5 }; return f51(n-1) * 2 }
m53 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m53
out("960.36", f51(6), m53["sum"](1, 2, max(id[int](int(9223372036854775807)), int(9223372036854775806))), m53["n"](), m53["n"]([]int{1, 2}...), m53["x"] == nil)
return id[uint32](uint32(2)) / (id[uint32](uint32(4)) | 1) ^ (id[uint32](uint32(2)) + uint32(1))
}
v54 := f49((p960_T2{id[int32](int32(0)) % (-2147483648), id[p960_T1](p960_T1(12)) | p960_T1(1)}))
_ = v54
_ = v54
out("960.37", v54)
v55 := f49((p960_T2{F0: (id[int32](int32(1)) % (id[int32](int32(3)) | 1))}))
_ = v55
_ = v55
out("960.38", v55)
out("960.39", v55, v54, p960_G39)
var v56 p960_T2 = (p960_T2{F1: id[p960_T1](p960_T1(0o0)) * p960_T1(1) << ((id[int8](int8(-125)) - int8(1)) & 127), F0: min(id[int32](int32(1)) | int32(2), int32(1<<(id[uint](uint(2))&63)))})
_ = v56
x61 := []p960_I57{p960_A58{9, 8}, &p960_B59{}, (*p960_B59)(nil), p960_F60(func(k int) int { return k + 6 }), nil}
_ = x61
for i, x62 := range x61 {
switch y := x62.(type) {
case nil:
out("960.40", i, y == nil)
case p960_A58:
y.w++
out("960.41", i, y.w, y.Area(1), x62.Area(1), x62 == p960_I57(p960_A58{1, 2}))
case *p960_B59:
out("960.42", i, y == nil, x62 == nil, y.Area(2), x62.Area(3), x62 == x62)
default:
out("960.43", i, x62.Area(4))
}
}
try("960.44", func() { out("960.45", x61[3] == x61[4]) })
_, o63 := any(p960_B59{}).(p960_I57)
_, _ = 0, o63
out("960.46", o63)
out("960.47", p960_g64(any(int(int(11))).(int), int(v56.F1), id[int](int(2)) << (id[uint8](uint8(0)) & 71)))
out("960.48", p960_g64(id[int16](int16(-507)), int16(id[int](int(9223372036854775806))), id[int](int(-9223372036854775808)) * int(9223372036854775807)))
out("960.50", p960_g64(id[uint16](uint16(65535)), tr("960.49", id[uint16](uint16(65535))), int(id[int64](int64(0)))))
out("960.51", v55, v56, v54)
out("960.52", v54, p960_G39, v56, v55)
}

// program 961
type p961_T1 float64

type p961_T2 struct {
	F0 [4]int32
	F1 bool
	F2 p961_T1
	F3 [4]int
}

func p961_f3(a4 [4]uint64, a5 p961_T1) int16 {
a5 *= a5
a4 = a4
a5 -= p961_T1(p961_T1(a5 * a5) / p961_T1(id[float64](float64(1))))
var v6 p961_T2 = (p961_T2{([4]int32{int32(2147483647), int32(0), int32(-35753586), int32(-2147483648)}), false, a5, [...][4]int{func() [4]int { if false { return ([4]int{int(-34)}) }; return ([4]int{int(70)}) }(), ([4]int{3: int(62)})}[0]})
_ = v6
return (id[int16](int16(0o42176)) << (id[int8](int8(0x0)) & 127)) * (id[int16](int16(1)) * int16(3))
}

func p961_f7(a8 bool, a9 int)  {
var v10 p961_T2
_ = v10
var fs11 []func() int
for i12 := 0; i12 < 4; i12++ {
fs11 = append(fs11, func() int { i12 += 3; return i12 })
if i12 == 1 { i12++; continue }
}
for n, f := range fs11 {
out("961.1", n, f(), f())
}
out("961.2", min(float32(id[float32](float32(1)) * float32(-1e30)), float32(id[float32](float32(-1e30)) + float32(3)), float32(id[float32](float32(-1e30)) * float32(-2.25)), float32((id[float32](float32(0.5)) / id[float32](float32(-2.25))))), max(float32(id[float32](float32(1)) * float32(-1e30)), float32(id[float32](float32(-1e30)) + float32(3)), float32(id[float32](float32(-1e30)) * float32(-2.25)), float32((id[float32](float32(0.5)) / id[float32](float32(-2.25))))))
z13 := complex(float64(4), float64(5))
_ = z13
z13 = z13*z13 + 7 - 3i
out("961.3", z13, real(z13), imag(z13), z13 == z13, -z13)
}

type p961_M16 uint

func (m p961_M16) Val(x uint) p961_M16 { return p961_M16(func() uint { if id[int](int(9223372036854775807)) >= int(-9223372036854775808) { return max(x, x) }; return x }()) }

func (m *p961_M16) Inc() *p961_M16 {
	*m += 3
	return m
}

func (m *p961_M16) Do(x uint) { v := *m; { m := v; _ = m; *(&v) = p961_M16(min(x, uint(m)) >> ((id[uint32](uint32(4294967295)) | uint32(0b1)) & 71)) }; *m = v }

type p961_M22 int

func (m p961_M22) Val(x int) p961_M22 { return p961_M22(int(1<<(id[uint](uint(24)) / 18446744073709551615&7))) }

func (m *p961_M22) Inc() *p961_M22 {
	*m += 3
	return m
}

func (m *p961_M22) Do(x int) { v := *m; { m := v; _ = m; *(&v) = p961_M22(x & int(m) << (id[int64](int64(1)) / (id[int64](int64(3)) | 1) & 127)) }; *m = v }

func p961_f14(a15 p961_T2)  {
m17 := p961_M16(tr("961.4", id[uint](uint(1))))
_ = m17
g18, h19 := m17.Val, m17.Inc
_, _ = g18, h19
var i20 any = m17
m17.Inc().Inc()
h19()
m17.Do(uint(id[uint](uint(0o0))))
out("961.5", m17, g18(2), i20, i20 == any(m17), i20.(p961_M16).Val(1))
out("961.6", (*p961_M16).Inc(&m17) == &m17)
out("961.7", m17)
for _, f := range []func(uint) p961_M16{m17.Val, m17.Val} {
m17++
out("961.8", f(1))
}
{
defer func(f func(uint) p961_M16) { out("961.9", f(1)) }(m17.Val)
m17--
}
switch _ = a15.F3[1]; ((uint(1<<((id[uint](uint(0o1)) - uint(0o1777777777777777777776))&7)) & 3)) {
case 3, id[uint](uint(0)) * uint(0):
case 0, 1:
}
m23 := p961_M22(int(id[uint32](uint32(0))))
_ = m23
g24, h25 := m23.Val, m23.Inc
_, _ = g24, h25
var i26 any = m23
m23.Inc().Inc()
h25()
m23.Do(a15.F3[3] / (a15.F3[1] | 1))
out("961.10", m23, g24(2), i26, i26 == any(m23), i26.(p961_M22).Val(1))
out("961.11", (*p961_M22).Inc(&m23) == &m23)
out("961.12", m23)
for _, f := range []func(int) p961_M22{m23.Val, i26.(p961_M22).Val} {
m23++
out("961.13", f(1))
}
{
defer func(f func(int) p961_M22) { out("961.14", f(1)) }(m23.Val)
m23--
}
}

var p961_G28 bool = (([4]float64{float64(1.0000001)})) == (([4]float64{float64(1e-3), float64(0x1.8p1)}))

var p961_G29 any = any(nil)

var p961_G30 p961_T2 = (p961_T2{any(([4]int32)(([4]int32{int32(0), int32(2147483646), int32(-61)}))).([4]int32), (id[float32](float32(-1e30)) == float32(1e-3)), p961_T1(id[int16](int16(32767))), ([4]int{int(1), int(-9223372036854775808), int(2), int(9223372036854775807)})})

func p961_main() {
c31 := make(chan int, 3)
_ = c31
c31 <- 1; c31 <- 2; c31 <- 3
out("961.15", <-c31*100 + <-c31*10 + <-c31)
out("961.16", p961_G29, p961_G30, p961_G28)
p961_G28, p961_G30.F1 = p961_G30.F1, p961_G28
x32 := uint64(func() uint64 { if p961_G28 { return (id[uint64](uint64(18446744073709551615)) - uint64(18446744073709551615)) }; return (id[uint64](uint64(2)) >> 32) }())
_ = x32
out("961.17", x32, int(x32), uint8(int(x32)), int32(uint8(int(x32))))
out("961.18", float32(x32), float64(x32), float32(float64(x32)))
x33 := float32(x32) / 3
_ = x33
out("961.19", x33, float32(x33), float64(x33), int64(int8(f2i(float64(x33)))), uint8(f2i(float64(x33))))
a34 := [2]uint64{id[uint64](uint64(18376622856381967685)) ^ uint64(1), id[uint64](uint64(0)) * uint64('a')}
_ = a34
a35, p36 := a34, &a34
_, _ = a35, p36
for i, x := range a34 {
a34[(i+1)%2] = x
}
out("961.20", a34, a35, a34 == a35, *p36 == a34)
for i, x := range p36 {
p36[(i+1)%2] = x
}
out("961.21", a34, len(p36))
func(x [2]uint64) { x[0] = tr("961.22", id[uint64](uint64(0o1777777777777777777776))); out("961.23", x) }(a34)
out("961.24", a34)
g37 := [2][2]uint64{a35, *p36}
_ = g37
g37[1][1], g37[0] = g37[0][1], g37[1]
out("961.25", g37)
var fs38 []func() int
for i39, j40 := 0, 10; i39 < j40; i39, j40 = i39+2, j40-1 {
p := &i39
_ = p
fs38 = append(fs38, func() int { i39 += 4; return i39 })
fs38 = append(fs38, func() int { j40 += 3; return j40 })
*p++
}
for n, f := range fs38 {
out("961.26", n, f(), f())
}
out("961.27", p961_G28, p961_G30, p961_G29, a34)
}

// program 994
type p994_T1 int16

func p994_f2(a3 [1]float32, a4 string, a5 p994_T1) (r6 uint64) {
r6 &= r6
a3[r6%1] += float32(a3[0] + float32(id[uintptr](uintptr(0b1110001110001000000101001111010001001101000101000111010001100110))))
for v7, v8 := uint8(0), uint8(4); v7 < v8; v7, v8 = v7+1, v8-1 {
if (a5 != a5 && a4 <= a4) {
continue
}
a3[0] = a3[0]
}
if v10 := uint32((-id[uint32](uint32(0)) + -id[uint32](uint32(4294967295)))); v10 == v10 && ((a5 | a5) == a5 | a5) {
a3[v10%1] -= func() float32 { if func() bool { if true { return false }; return false }() { return a3[v10%1] }; return float32(id[int16](int16(2))) }()
v11 := int16(id[int32](int32(0))) <= id[int16](int16(0b1110010000111)) &^ int16(2) || (p994_T1(2) >= a5) && a5 <= a5
_ = v11
_ = v11
} else {
if (!(id[int16](int16(1)) <= int16(32767))) {
return r6
}
r6 = uint64(min(id[int32](int32(-83)), int32(2))) - r6
}
if ((([1]int{int(-3642829986738974665)})) == (([1]int{int(-90)}))) {
if ([...]bool{id[int32](int32(3)) >= int32(-2147483648), id[int16](int16(0)) < int16(80)}[uint(a5)%2]) {
a5 = a5 + -(a5 ^ a5)
a4, a4 = a4, a4
for v12, v13 := range string(cut(string(a4 + a4))) {
_, _ = v12, v13
a4 += a4
a4 = string(cut(string(a4)))
}
} else {
a4 += a4
a4 = string(cut(string(a4)))
a5 >>= id[uint8](uint8(0))
}
var v15 p994_T1 = p994_T1(int32(id[uint32](uint32(0))) >> max(id[uint8](uint8(254)), uint8(3), id[uint8](uint8(3)) - uint8(1)))
_ = v15
} else {
v16 := uint32(id[uint32](uint32(0b11100000000000000010011010101100)) * uint32(0) % (max(id[uint32](uint32(2422171764)), uint32(3)) | 1) &^ ((id[uint32](uint32(0)) & uint32(0x3ac0ab01)) &^ [...]uint32{uint32(0), uint32(4294967295), uint32(0)}[uint(a5)%3]))
_ = v16
_ = v16
w17 := 0
_ = w17
for {
w17++
if w17 > 3 {
break
}
var v19 uint8 = uint8(len(string(cut(string(("\xed\xa0\x80xyz\xed\xa0\x80é" + a4))))))
_ = v19
}
for range 5 {
for v22, v23 := range string(cut(string(a4 + func() string { if false { return a4 }; return a4 }()))) {
_, _ = v22, v23
a5++
}
v25 := float64(float64(float64(0) + float64(-id[float64](float64(1.0000001)))))
_ = v25
_ = v25
}
}
return r6 % 2 >> 1
}

func p994_f26()  {
v27 := int16(int16(id[int64](int64(1))))
_ = v27
p28 := &v27
_ = p28
p29 := &p28
_ = p29
**p29 = ^id[int16](int16(2))
out("994.1", v27, *p28)
*p29 = new(int16)
out("994.2", p28 == &v27, *p28, *p28 == v27)
*p28, *p29 = v27 ^ v27, &v27
out("994.3", *p28, p28 == *p29)
for v30 := range v27 & 3 {
_ = v30
f33 := func(a32 bool) p994_T1 {
if ((a32 || a32)) {
return (id[p994_T1](p994_T1(2)) | p994_T1(3)) >> ((id[uint16](uint16(65534)) - uint16(39015)) & 71)
}
var v34 int
_ = v34
f35 := func(n int) func(a, b int) int { out("994.4", n); return func(a, b int) int { return n + a*b } }
_ = f35
out("994.9", f35(tr("994.5", 0))(tr("994.6", 1), f35(tr("994.7", 2))(1, tr("994.8", 1))))
return p994_T1(-23115) &^ (id[p994_T1](p994_T1(32767)) / (id[p994_T1](p994_T1(32766)) | 1))
}
v36 := f33((([1]int{})) == (([1]int{int(0)})) && false)
_ = v36
_ = v36
out("994.10", v36)
}
}

type p994_I37 interface{ Area(int) int }

type p994_A38 struct{ w, h int }

func (a p994_A38) Area(k int) int { return a.w*a.h + k }

type p994_B39 struct{ r []int }

func (b *p994_B39) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p994_F40 func(int) int

func (f p994_F40) Area(k int) int { return f(k) * 2 }

type p994_I44 interface{ Area(int) int }

type p994_A45 struct{ w, h int }

func (a p994_A45) Area(k int) int { return a.w*a.h + k }

type p994_B46 struct{ r []int }

func (b *p994_B46) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p994_F47 func(int) int

func (f p994_F47) Area(k int) int { return f(k) * 2 }

type p994_P51[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p994_P51[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p994_P51[K, V]) Swap(f func(V) K, g func(K) V) p994_P51[K, V] { return p994_P51[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p994_P51[_, V]) Val() V { return p.v }

type p994_L52[T any] struct {
	next *p994_L52[T]
	val  T
}

func (l *p994_L52[T]) Push(x T) *p994_L52[T] { return &p994_L52[T]{l, x} }

func (l *p994_L52[T]) All() func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		i := 0
		for p := l; p != nil; p = p.next {
			if !yield(i, p.val) {
				return
			}
			i++
		}
	}
}

func p994_main() {
x41 := []p994_I37{p994_A38{4, 1}, &p994_B39{}, (*p994_B39)(nil), p994_F40(func(k int) int { return k + 0 }), nil}
_ = x41
for i, x42 := range x41 {
switch y := x42.(type) {
case nil:
out("994.11", i, y == nil)
case p994_A38:
y.w++
out("994.12", i, y.w, y.Area(1), x42.Area(1), x42 == p994_I37(p994_A38{1, 2}))
case *p994_B39:
out("994.13", i, y == nil, x42 == nil, y.Area(2), x42.Area(3), x42 == x42)
default:
out("994.14", i, x42.Area(4))
}
}
try("994.15", func() { out("994.16", x41[0] == x41[2]) })
_, o43 := any(p994_A38{}).(p994_I37)
_, _ = 0, o43
out("994.17", o43)
x48 := []p994_I44{p994_A45{3, 4}, &p994_B46{}, (*p994_B46)(nil), p994_F47(func(k int) int { return k + 0 }), nil}
_ = x48
for i, x49 := range x48 {
switch y := x49.(type) {
case nil:
out("994.18", i, y == nil)
case p994_A45:
y.w++
out("994.19", i, y.w, y.Area(1), x49.Area(1), x49 == p994_I44(p994_A45{1, 2}))
case *p994_B46:
out("994.20", i, y == nil, x49 == nil, y.Area(2), x49.Area(3), x49 == x49)
default:
out("994.21", i, x49.Area(4))
}
}
try("994.22", func() { out("994.23", x48[4] == x48[3]) })
_, o50 := any(p994_A45{}).(p994_I44)
_, _ = 0, o50
out("994.24", o50)
var p53 p994_P51[uint, bool]
out("994.25", p53.Put(id[uint](uint(0)) * uint('3'), ((any(p994_T1(p994_T1(32766)))) != (any(string("\xff\x00\"\x00"))))), p53.Put(id[uint](uint(18446744073709551615)) << (id[int64](int64(2)) & 63), true))
out("994.26", p53, p53.Val(), strings.Contains(fmt.Sprintf("%T", p53), "["))
out("994.28", p53.Swap(func(a bool) uint { return tr("994.27", uint(id[uint16](uint16(65535)))) }, func(a uint) bool { return !(!true) }))
var l54 *p994_L52[bool]
l54 = l54.Push(true || false)
l54 = l54.Push(func() bool { if false { return false }; return false }())
l54 = l54.Push(id[uint](uint(18446744073709551615)) >= uint(2))
L57:
for v55, v56 := range l54.All() {
out("994.29", v55, v56)
if (!v56) {
continue L57
}
}
p53q := p994_P51[uint, p994_P51[int, string]]{}
_ = p53q
p53q.v.Put(4, "")
out("994.30", p53q.v.v, p53q.v.n, p53q)
try("994.32", func() {
x := id[string]("\xff0")
_ = x
i := (id[int](int(0))) & 3
_ = i
out("994.31", x[i])
})
}

// program 1004
type p1004_T1 struct {
	F0 [1]string
	F1 int
}

func p1004_f2(a3 p1004_T1, a4 int, a5 p1004_T1) (r6 [3]string) {
a4, a4 = a4, a4
w7 := 0
_ = w7
L8:
for w7 < 3 {
w7++
for v9 := range a4 & 3 {
_ = v9
v11 := (p1004_T1{F1: v9, F0: ([1]string{a5.F0[uint(w7)%1]})})
_ = v11
_ = v11
for v12, v13 := range a3.F0[uint(v9)%1] {
_, _ = v12, v13
v13 = ((v13 - int32(1<<(id[uint](uint(1))&7))) >> 8)
v9 := ([1]int16{})
_ = v9
_ = v9
}
}
if (uintptr(18446744073709551614) <= id[uintptr](uintptr(2)) | uintptr(0)) {
continue L8
}
}
return r6
}

func p1004_f16(a17 float64, a18 int32, a19 int) p1004_T1 {
a18, a18 = a18, int32(uintptr(id[uint32](uint32(1))))
return (p1004_T1{F1: int(id[int16](int16(24635)))})
}

func p1004_f20(a21 p1004_T1, a22 uint64) (r23 bool) {
a21.F1--
v24 := float64(float64(func() float64 { if r23 { return -id[float64](float64(3)) }; return float64(id[float64](float64(16777217)) - float64(1e10)) }() + float64(id[int16](int16(0o3)) * int16(32766))))
_ = v24
_ = v24
v24, v24 = float64((v24 * float64(float64(16777217) - v24))), func() float64 { if r23 && r23 { return v24 }; return float64(v24 / v24) }()
return !(r23 || r23)
}

func p1004_f25(a26 p1004_T1) (int8, []p1004_T1) {
m27 := map[float32]int{}
_ = m27
n28 := float32(math.NaN())
_ = n28
m27[n28] = 1
m27[n28] = 2
m27[0] = a26.F1 &^ int(0b111111111111111111111111111111111111111111111111111111111111110)
m27[float32(math.Copysign(0, -1))]++
delete(m27, n28)
n29 := 0
_ = n29
for k, v := range m27 {
if k != k {
n29 += v
}
}
_, o30 := m27[n28]
_, _ = 0, o30
out("1004.1", len(m27), n29, o30, m27[0])
a31 := [2]float32{n28, 1}
_ = a31
out("1004.2", a31 == a31, any(a31) == any(a31), min(n28, 1), max(1, n28))
var v32 bool = ((a26) != (a26) && (a26.F0[0] < a26.F0[0] || ((p1004_T1{a26.F0, a26.F1})) != (a26)))
_ = v32
return int8(1<<(id[uint](uint(3)) * uint(0)&63)), ([]p1004_T1{})
}

func p1004_f33(a34 float64, a35 string) ([2]int32, bool) {
v36 := (p1004_T1{F0: ([1]string{})})
_ = v36
_ = v36
a34 *= float64(a34 + a34)
return ([2]int32{id[int32](int32(904462732)) + int32(3)}), (([3]int64{2: int64(3)})) == (([3]int64{int64(2), int64(0b10), int64(6)}))
}

var p1004_G37 p1004_T1 = func() p1004_T1 { if false { return (p1004_T1{}) }; return (p1004_T1{([1]string{"xyz"}), int(-4689747951676264275)}) }()

var p1004_G38 p1004_T1 = p1004_f16(float64(-1e30), int32(-86), id[int](int(9223372036854775807)) / 9223372036854775807)

func p1004_va49(k int, xs ...uintptr) (int, bool, []uintptr) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p1004_main() {
p1004_G38.F1 = p1004_G37.F1 % (-1)
w39 := 0
_ = w39
for w39 < 5 {
w39++
v41, v42 := p1004_f33(float64(float64((id[float64](float64(1e10)) * float64(0))) / min(id[float64](float64(1e-3)), float64(0))), string(func(s43 string, n uint) string { return s43[n%uint(len(s43)+1):] }(p1004_G38.F0[uint(w39)%1], any(uint(uint(6359046377076362470))).(uint))))
_, _ = v41, v42
_, _ = v41, v42
out("1004.3", v41, v42)
}
out("1004.4", p1004_G37, p1004_G38)
var v44 uintptr = any(uintptr((id[uintptr](uintptr(0)) / (id[uintptr](uintptr(0)) | 1)))).(uintptr) * uintptr(3)
_ = v44
out("1004.5", p1004_G37, p1004_G38, v44)
a45 := [4]int{p1004_G38.F1 + p1004_G37.F1, p1004_G38.F1, p1004_G38.F1, p1004_G38.F1 &^ p1004_G37.F1}
_ = a45
a46, p47 := a45, &a45
_, _ = a46, p47
for i, x := range a45 {
a45[(i+1)%4] = x
}
out("1004.6", a45, a46, a45 == a46, *p47 == a45)
for i, x := range p47 {
p47[(i+1)%4] = x
}
out("1004.7", a45, len(p47))
func(x [4]int) { x[0] = p1004_G37.F1; out("1004.8", x) }(a45)
out("1004.9", a45)
g48 := [2][4]int{a46, *p47}
_ = g48
g48[1][2], g48[0] = g48[0][1], g48[1]
out("1004.10", g48)
p1004_G38.F0 = p1004_G37.F0
out("1004.11", v44, a45, p1004_G38)
s50 := []uintptr{v44, v44}
_ = s50
a51, b52, c53 := p1004_va49(1, s50...)
_, _, _ = a51, b52, c53
out("1004.12", a51, b52, c53, s50)
a51, b52, _ = p1004_va49(1)
out("1004.13", a51, b52)
a51, b52, c53 = p1004_va49(0, uintptr(id[uint32](uint32(0))))
out("1004.14", a51, b52, c53)
out(fmt.Sprint(p1004_va49(1, nil...)))
out("1004.15", p1004_G38, a45, p1004_G37)
p1004_G38.F0[0] += p1004_G38.F0[v44%1]
p1004_G38.F0[0] = string(cut(string(p1004_G38.F0[0])))
for v54 := int(0); v54 < 5; v54++ {
try("1004.16", func() {
var f func(int) int
f(+p1004_G37.F1)
})
}
f58 := func() (r56 int, e57 error) {
for v59 := range 3 {
defer func() { out("1004.17", v59, r56) }()
}
defer func() { r56 = (id[int](int(1)) + int(0)) / 3 }()
return r56, nil
}
v60, v61 := f58()
_, _ = v60, v61
out("1004.18", v60, v61)
out("1004.19", p1004_G37, a45, v44, p1004_G38)
}

// program 1010
type p1010_T1 struct {
	F0 int
	F1 any
}

func p1010_f2(a3 [2]int, a4 [2]string) (r5 [3]int) {
r5[2] *= (^r5[1] >> ((id[int8](int8(1)) - int8(0b1111111)) & 127))
r5[1] = r5[2]
return ([3]int{r5[0] & r5[2], a3[0] + a3[1]})
}

func p1010_f6(a7 [2]int64) [1]float64 {
a7, a7 = a7, a7
g8 := 0
_ = g8
L9:
g8++
{
a7[1] = [...]int64{a7[0], int64(uint64(1<<(id[uint](uint(1))&63)))}[0]
}
if g8 < 3 {
goto L9
}
return ([1]float64{float64(1e10)})
}

func p1010_f10() [4]uint32 {
if v11 := string(string(rune(-1))); v11 == v11 && ((id[int](int(0x59)) ^ int(-9223372036854775808) == int(len(v11)))) {
var v12 *[4]float32 = ptrto(([4]float32{float32(-1e30), max(id[float32](float32(1)), float32(1e-3))}))
_ = v12
} else if ((func() any { if true { return any(float32(float32(3))) }; return any(uint32(uint32(0))) }()) != (any(string(v11)))) {
try("1010.2", func() {
var k func(int) bool
for i := range func(y func(int) bool) { k = y; y(1) } {
out("1010.1", i)
}
k(3)
})
}
func() {
defer out("1010.3")
defer func() { recover() }()
defer out("1010.4", recover())
panic(id[int](int(0o3)) - int(-9223372036854775808))
}()
return ([4]uint32{2: uint32(id[int32](int32(81)))})
}

func p1010_f13() (r14 map[bool]int, r15 any) {
r14 = r14
var v16 *bool = ptrto(bool(!((([2]bool{1: true})) == (([2]bool{1: false})))))
_ = v16
return (map[bool]int{}), any(uint32(uint32(0)))
}

func p1010_g17[S ~[]E, E, R any](s S, f func(int, E) R, keep func(R) bool) (r []R, n int) {
	for i, e := range s {
		if x := f(i, e); keep == nil || keep(x) {
			r = append(r, x)
		} else {
			n++
		}
	}
	return
}

func p1010_va25(k int, xs ...bool) (int, bool, []bool) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p1010_main() {
r18, n19 := p1010_g17([]string{string(cut(string(id[string]("bc\xed\xa0\x80\xed\xa0\x80\xff") + "\xed\xa0\x80\xed\xa0\x80"))), "0é\xed\xa0\x80 ", string(rune(id[int32](int32(2147483647))))}, func(i int, e string) int { return int(id[uint16](uint16(3))) >> ((id[int16](int16(0)) | int16(-64)) & 63) }, nil)
_, _ = r18, n19
out("1010.5", r18, n19, len(r18))
f22 := func() (r20 uintptr, e21 error) {
defer func() { r20 = r20 }()
return id[uintptr](uintptr(2)) >> (id[uint8](uint8(255)) << 1), nil
}
v23, v24 := f22()
_, _ = v23, v24
out("1010.6", v23, v24)
s26 := []bool{(any(([4]int8)(([4]int8{int8(0b1111110), int8(0o0)})))) != (any(int(int(0x7fffffffffffffff)))), (id[int](int(3)) >= int(11))}
_ = s26
a27, b28, c29 := p1010_va25(1, s26...)
_, _, _ = a27, b28, c29
out("1010.7", a27, b28, c29, s26)
a27, b28, _ = p1010_va25(1)
out("1010.8", a27, b28)
a27, b28, c29 = p1010_va25(0, true && false)
out("1010.9", a27, b28, c29)
out(fmt.Sprint(p1010_va25(1, nil...)))
try("1010.12", func() {
for i := range func(y func(int) bool) { defer func() { out("1010.10", fmt.Sprint(recover())) }(); y(1); y(2) } {
if i == 9 { panic("body") }
out("1010.11", i)
}
})
}

// program 1042
type p1042_T1 struct {
	F0 [4]string
	F1 string
	F2 [3]float32
}

func p1042_f2() uint16 {
if v3 := float32(float32(float32(id[float32](float32(0.5))) - float32(id[uint8](uint8(2))))); v3 == v3 && (true && true || false) {
if (false) {
return id[uint16](uint16(0b1)) * uint16(1) << (id[int8](int8(126)) >> (id[uint32](uint32(2)) & 71) & 127)
}
v3 += float32(float32(id[float32](float32(-2.25)) * float32(1e-3)) + -v3)
}
var v5 p1042_T1 = (p1042_T1{F0: ([4]string{""}), F1: string(cut(string(string(func(s4 string, n uint) string { return s4[n%uint(len(s4)+1):] }("", id[uint](uint(0)))) + string(rune(id[int32](int32(-85))))))), F2: ([3]float32{func() float32 { if false { return float32(0.5) }; return float32(0x1.8p1) }(), -id[float32](float32(3))})})
_ = v5
return -(^id[uint16](uint16(0)))
}

func p1042_f6() ([]uint16, []int) {
v7 := ptrto(float64(max(-id[float64](float64(1.0000001)), func() float64 { if false { return float64(0.5) }; return float64(1) }())))
_ = v7
_ = v7
out("1042.1", min(id[uintptr](uintptr(3)) & uintptr(';'), id[uintptr](uintptr(85)) | uintptr(0)), max(id[uintptr](uintptr(3)) & uintptr(';'), id[uintptr](uintptr(85)) | uintptr(0)))
z8 := complex(float64(-4), float64(5))
_ = z8
z8 = z8*z8 + 8 - 3i
out("1042.2", z8, real(z8), imag(z8), z8 == z8, -z8)
f11 := func() (r9 int, e10 error) {
defer func() { r9 = r9 }()
for v12 := range 3 {
defer func() { out("1042.3", v12, r9) }()
}
return r9 << 32, nil
}
v13, v14 := f11()
_, _ = v13, v14
out("1042.4", v13, v14)
return ([]uint16{uint16(1<<(id[uint](uint(2))&63)), id[uint16](uint16(1)) - uint16(23085), id[uint16](uint16(2)) | uint16(2)}), ([]int)(nil)
}

var p1042_G15 int16 = -(id[int16](int16(-53)) & int16(2))

var p1042_G16 p1042_T1 = (p1042_T1{F2: ([3]float32{float32(1e10), float32(1)}), F0: ([4]string{"\t\U0001F600", "\t\xed\xa0\x80", "\xff\xe4\xb8\xed\xa0\x80"})})

func p1042_main() {
p1042_G15, p1042_G15 = p1042_G15, +p1042_G15
try("1042.6", func() {
y := (id[uint8](uint8(0)) - uint8(249)) / (id[uint8](uint8(3)) % (id[uint8](uint8(254)) | 1) | 1) & 1
_ = y
out("1042.5", uint8(id[uint64](uint64(18446744073709551614))) % y)
})
out("1042.7", p1042_G16, p1042_G15)
const k17 = len("xyz")
out("1042.8", int64(k17), int(k17), uint(k17), int32(k17))
c18 := make(chan p1042_T1, 3)
_ = c18
go func() {
defer close(c18)
c18 <- id[p1042_T1]((p1042_T1{([4]string{}), func() string { if true { return " bc" }; return "\xe4\xb8bc世" }(), ([3]float32{0: float32(3)})}))
c18 <- id[p1042_T1](func() p1042_T1 { if !true { return (p1042_T1{F0: ([4]string{3: "\xc3\xff\n"}), F1: "a\"", F2: ([3]float32{1: float32(1.0000001)})}) }; return (p1042_T1{([4]string{" ", "\n"}), "\xed\xa0\x80xyz", ([3]float32{2: float32(0.5)})}) }())
c18 <- id[p1042_T1]((p1042_T1{F0: ([4]string{"", " \n\n", "a"}), F1: "", F2: ([3]float32{1: float32(3)})}))
}()
for v20 := range c18 {
out("1042.9", v20)
}
d19, okd19 := <-c18
_, _ = d19, okd19
out("1042.10", d19, okd19, len(c18), cap(c18))
x21 := int16(int16(id[int](int(0x2)) - int(5461363225658673127)))
_ = x21
out("1042.11", x21, uint64(x21), int(uint64(x21)), uint32(int(uint64(x21))))
out("1042.12", float32(x21), float64(x21), float32(float64(x21)))
x22 := float64(x21) / 3
_ = x22
out("1042.13", x22, float32(x22), float64(x22), int64(int16(f2i(float64(x22)))), uint8(f2i(float64(x22))))
m23 := map[[2]uint8]bool{[2]uint8{0, 4}: (false || false), [2]uint8{1, 4}: (any(uint(uint(0)))) != (any(p1042_T1((p1042_T1{p1042_G16.F0, p1042_G16.F0[uint(p1042_G15)%4], p1042_G16.F2}))))}
_ = m23
m23[[2]uint8{0, 4}] = false || false || false
m23[[2]uint8{0, 4}] = false
m23[[2]uint8{0, 4}] = (p1042_G16) != (p1042_G16) || false && false
out("1042.14", len(m23))
n24 := 0
_ = n24
for k, v := range m23 {
_, _ = k, v
n24 += len(fmt.Sprint(k, v))
}
out("1042.15", n24, len(m23))
out("1042.16", p1042_G15, p1042_G16)
}

// program 1060
type p1060_T1 uint

type p1060_T2 struct {
	F0 int
	F1 bool
}

func p1060_f3(a4 [3]int) p1060_T1 {
a4[0] = (int(id[int64](int64(0))) & a4[0] | int(id[int32](int32(1))))
for v5, v6 := range string([]rune(func() string { if false { return "\xed\xa0\x80\x00" }; return "\xed\xa0\x80\né\xff" }())) {
_, _ = v5, v6
a4[uint(v6)%3]++
v6 = v6
}
return p1060_T1(id[int8](int8(-128))) | p1060_T1(a4[1])
}

func p1060_f8() [4]string {
if v9 := uint16(id[uint16](uint16(0)) >> (id[int64](int64(9223372036854775806)) & 63) >> (int32(id[int64](int64(9223372036854775807))) & 127)); v9 == v9 && ((true || true) && !false) {
w10 := 0
_ = w10
for {
w10++
if w10 > 1 {
break
}
v9++
}
v9 %= [...]uint16{v9, v9}[v9%2] % (v9 + v9 | 1) | 1
} else if ("xyz" >= string([]byte(id[string]("bc\xe4\xb8\t世")))) {
v9 = uint16(1<<(id[uint](uint(18281821942989154244))&63))
} else {
if int(id[int16](int16(-32768))) < int(2) {
v9 = v9
} else {
if float64(1e10) <= float64(id[float64](float64(0x1.8p1)) / id[float64](float64(-7.75))) {
v9--
} else if ((id[uint32](uint32(78)) != uint32(0)) || id[uint32](uint32(1)) == uint32(3)) {
v9 = uint16((id[uint32](uint32(1)) | uint32(2)) << (min(id[uint32](uint32(0)), uint32(1)) & 71))
v9 = uint16(id[p1060_T1](p1060_T1(9)))
}
}
v9++
v9 = uint16(1<<(id[uint](uint(40)) % (id[uint](uint(18446744073709551615)) | 1) % (id[uint](uint(18446744073709551614)) + uint(0) | 1)&63))
}
return ([4]string{2: "\u00e90"})
}

func p1060_f12(a13 int, a14 map[string]p1060_T2, a15 []uint16)  {
f18 := func(a16 int, a17 int) [3]int32 {
for v19, v20 := range string(cut(fmt.Sprint(any(uintptr(uintptr(0b1))).(uintptr)))) {
out("1060.1", v19, v20)
if true {
a16 %= (int(9223372036854775806) - a13) & a16 | 1
a16 = int(f2i(float64(0.1)))
} else if (true) {
v19 = ((a16 - (a13 ^ v19)) - int(f2i(-id[float64](float64(0.5)))))
v22 := int64(any(int64(int64(id[uint64](uint64(48)) % 16))).(int64))
_ = v22
_ = v22
}
}
return ([3]int32{id[int32](int32(1110218897)) << 0, tr("1060.2", id[int32](int32(2)))})
}
v23 := f18(int(2), id[int](int(1)) | int(0))
_ = v23
_ = v23
out("1060.3", v23)
if true {
s24 := []p1060_T2{(p1060_T2{int(9223372036854775806), false}), (p1060_T2{a13, false}), (p1060_T2{a13, false}), (p1060_T2{int(9223372036854775806), true}), (p1060_T2{F1: false, F0: a13})}
_ = s24
s25 := s24[2:5:5]
_ = s25
out("1060.4", s25, len(s25), cap(s25))
s24[1] = (p1060_T2{a13, true})
out("1060.5", [1]p1060_T2(s24[:1]), *(*[1]p1060_T2)(s24))
s25 = clip(append(clip(s25), s24...))
out("1060.6", s24, s25, len(s25), cap(s25))
s26 := append([]p1060_T2(nil), s25...)
_ = s26
_ = s26
f29 := func() (r27 float32, e28 error) {
defer func() { r27 = float32(r27 + r27) }()
for v30 := range 3 {
defer func() { out("1060.7", v30, r27) }()
}
return max(float32(r27 / r27), float32(r27 * r27)), nil
}
v31, v32 := f29()
_, _ = v31, v32
out("1060.8", v31, v32)
v23 := tr("1060.9", id[bool](false)) || true
_ = v23
_ = v23
} else if (((id[p1060_T1](p1060_T1(0b0)) != p1060_T1(0)) == (true || false))) {
a34 := [3]uint8{id[uint8](uint8(0)) &^ uint8(1), id[uint8](uint8(0x1)) >> (id[int16](int16(31798)) & 127), id[uint8](uint8(254)) & uint8(41)}
_ = a34
a35, p36 := a34, &a34
_, _ = a35, p36
for i, x := range a34 {
a34[(i+1)%3] = x
}
out("1060.10", a34, a35, a34 == a35, *p36 == a34)
for i, x := range p36 {
p36[(i+1)%3] = x
}
out("1060.11", a34, len(p36))
func(x [3]uint8) { x[0] = (id[uint8](uint8(3)) &^ uint8(0)); out("1060.12", x) }(a34)
out("1060.13", a34)
g37 := [2][3]uint8{a35, *p36}
_ = g37
g37[1][1], g37[0] = g37[0][1], g37[1]
out("1060.14", g37)
}
}

type p1060_I41 interface{ Area(int) int }

type p1060_A42 struct{ w, h int }

func (a p1060_A42) Area(k int) int { return a.w*a.h + k }

type p1060_B43 struct{ r []int }

func (b *p1060_B43) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p1060_F44 func(int) int

func (f p1060_F44) Area(k int) int { return f(k) * 2 }

func p1060_f38() (r39 map[[2]uint8][3]int32, r40 p1060_T2) {
x45 := []p1060_I41{p1060_A42{8, 8}, &p1060_B43{}, (*p1060_B43)(nil), p1060_F44(func(k int) int { return k + 0 }), nil}
_ = x45
for i, x46 := range x45 {
switch y := x46.(type) {
case nil:
out("1060.15", i, y == nil)
case p1060_A42:
y.w++
out("1060.16", i, y.w, y.Area(1), x46.Area(1), x46 == p1060_I41(p1060_A42{1, 2}))
case *p1060_B43:
out("1060.17", i, y == nil, x46 == nil, y.Area(2), x46.Area(3), x46 == x46)
default:
out("1060.18", i, x46.Area(4))
}
}
try("1060.19", func() { out("1060.20", x45[4] == x45[2]) })
_, o47 := any(p1060_B43{}).(p1060_I41)
_, _ = 0, o47
out("1060.21", o47)
r40.F0 -= r40.F0
p1060_f12((r40.F0 << id[uint](uint(8359811344327740306))) >> 200, (map[string]p1060_T2{}), any(([]uint16)(([]uint16{uint16(1), uint16('T')}))).([]uint16))
m48 := map[int]int{}
_ = m48
m48[tr("1060.22", 2)] = tr("1060.23", 0)
m48[tr("1060.24", 1)] += tr("1060.25", 2)
out("1060.26", m48)
return
}

var p1060_G49 map[bool][2]int = (map[bool][2]int{})

func p1060_main() {
p1060_G49 = (map[bool][2]int{true: ([2]int{}), false: ([2]int{int(0b111101010011010101011111000111100110111101100010101000010010110)})})
p1060_G49 = (map[bool][2]int{})
v50, v51 := p1060_f38()
_, _ = v50, v51
_, _ = v50, v51
out("1060.27", v51)
out("1060.28", v51)
if v51.F1 {
a52 := [3]uint64{id[uint64](uint64(2)) | uint64(18446744073709551615), (id[uint64](uint64(18446744073709551615)) &^ uint64(0o1777777777777777777776)), id[uint64](uint64(1)) - uint64(0)}
_ = a52
a53, p54 := a52, &a52
_, _ = a53, p54
for i, x := range a52 {
a52[(i+1)%3] = x
}
out("1060.29", a52, a53, a52 == a53, *p54 == a52)
for i, x := range p54 {
p54[(i+1)%3] = x
}
out("1060.30", a52, len(p54))
func(x [3]uint64) { x[0] = uint64(id[uint16](uint16(3))); out("1060.31", x) }(a52)
out("1060.32", a52)
g55 := [2][3]uint64{a53, *p54}
_ = g55
g55[1][0], g55[0] = g55[0][1], g55[1]
out("1060.33", g55)
a52[0] = a52[0]
try("1060.34", func() {
var e error
_ = e.Error()
})
} else {
switch x56 := any(int16(id[int16](int16(-32768)) & int16(1))).(type) {
case []p1060_T1:
_ = x56
out("1060.35", x56)
case []p1060_T2, []int:
out("1060.36", x56)
v51.F0 += v51.F0
case p1060_T2:
_ = x56
out("1060.37", x56)
default:
out("1060.38", fmt.Sprintf("%T", x56))
}
}
var f57, g58 func(int) int
f57 = func(n int) int { if n <= 0 { return 6 }; return g58(n-1) + n }
g58 = func(n int) int { if n <= 0 { return 4 }; return f57(n-1) * 2 }
m59 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m59
out("1060.40", f57(4), m59["sum"](1, 2, tr("1060.39", v51.F0)), m59["n"](), m59["n"]([]int{1, 2}...), m59["x"] == nil)
v50 = (map[[2]uint8][3]int32{[2]uint8{0, 3}: ([3]int32{}), [2]uint8{1, 1}: ([3]int32{int32(id[uint64](uint64(18446744073709551615))), tr("1060.41", id[int32](int32(2)))}), [2]uint8{2, 0}: ([3]int32{min(id[int32](int32(0b1)), int32(0)), id[int32](int32(0)) ^ int32(0), id[int32](int32(-2147483648)) << (id[int32](int32(2147483646)) & 7)})})
out("1060.42", v51)
try("1060.44", func() {
var k func(int) bool
for i := range func(y func(int) bool) { k = y; y(1) } {
out("1060.43", i)
}
k(3)
})
v50 = (map[[2]uint8][3]int32{})
try("1060.46", func() {
var p *[3]int
out("1060.45", len(p))
for i := range p { _ = i }
for _, v := range p { _ = v }
})
out("1060.47", v51)
out("1060.48", v51)
}

// program 1103
type p1103_T1 struct {
	F0 bool
	F1 string
	F2 [3]int
	F3 [4]float32
}

type p1103_T2 int16

type p1103_T3 float64

func p1103_f4() float64 {
for v5 := int64(0); v5 < 3; v5++ {
}
for v7 := range 5 {
_ = v7
v9 := (p1103_T1{!(id[int64](int64(-65982963631317378)) > int64(9223372036854775807)), "bc\n", func() [3]int { if (true && true) { return ([3]int{v7, v7, v7}) }; return ([3]int{v7, v7}) }(), ([4]float32{float32(id[int8](int8(-94))), float32(1e-3), float32(id[float32](float32(0)) + float32(16777217))})})
_ = v9
_ = v9
switch ((int(id[p1103_T2](p1103_T2(32767)) >> (id[uint](uint(18446744073709551614)) & 71)) & 3)) {
case 1, 2:
v7 = v7
default:
}
w10 := 0
_ = w10
for {
w10++
if w10 > 4 {
break
}
if (((p1103_T1{F2: v9.F2, F1: v9.F1})) == (v9)) {
v9.F3 = v9.F3
v12 := int(v7)
_ = v12
_ = v12
v9.F2[uint(w10)%3] = int(id[uint64](uint64(78)) % 5 | uint64(1))
} else {
v9.F2[0] = v9.F2[uint(v7)%3] << uint8(int(id[uint](uint(0x15))))
v7 = int((w10 + v9.F2[uint(w10)%3]) &^ w10)
if ((p1103_T3(id[p1103_T3](p1103_T3(-1e30)) + p1103_T3(0.5)) > p1103_T3((id[p1103_T3](p1103_T3(1e10)) * p1103_T3(0.5))))) {
break
}
}
for v13 := uint8(0); v13 < 2; v13++ {
var v15 [2]uint32 = ([2]uint32{1: uint32(id[int64](int64(0b0))) * (id[uint32](uint32(4294967294)) / (id[uint32](uint32(2)) | 1))})
_ = v15
}
}
}
return float64(-id[float64](float64(0.5)) * float64(id[float32](float32(1e-3))))
}

func p1103_f16(a17 int64, a18 float64)  {
try("1103.2", func() {
n := (int(^id[int32](int32(-2147483648)))) % 3
_ = n
out("1103.1", len(make([]int, n)))
})
}

var p1103_G19 map[string]int16 = (map[string]int16{"k1": int16(len(id[string](""))), "\xff": int16(id[uint32](uint32(0)))})

var p1103_G20 map[string]uint32 = (map[string]uint32{"": id[uint32](uint32(0)) - uint32(0x2)})

var p1103_G21 map[bool]string = (map[bool]string{true: "xyz", false: " \x00\u00e9"})

func p1103_g28[T integer](x, y T, n int) T {
y = y
return y
}

func p1103_main() {
s22 := []float32{float32(id[float32](float32(16777217)) * float32(16777217)), -id[float32](float32(-1e30)), tr("1103.3", id[float32](float32(1e10))), -id[float32](float32(16777217)), float32(id[int8](int8(15))), float32(id[float32](float32(-7.75)) * float32(0))}
_ = s22
s23 := s22[5:5]
_ = s23
out("1103.4", s23, len(s23), cap(s23))
c25 := cap(s23)
_ = c25
s23 = append(s23, float32(id[float32](float32(1)) / id[float32](float32(0x1.8p1))), float32((id[float32](float32(-7.75)) * float32(-2.25))))
if len(s23) > c25 {
s23 = clip(s23)
}
c26 := cap(s23)
_ = c26
s23 = append(s23, -id[float32](float32(1)), float32(id[float32](float32(1e10)) + float32(1e-3)))
if len(s23) > c26 {
s23 = clip(s23)
}
s23 = clip(append(clip(s23), s22...))
out("1103.5", s22, s23, len(s23), cap(s23))
s24 := append([]float32(nil), s23...)
_ = s24
_ = s24
out("1103.6", p1103_G20, s22, p1103_G19)
v27 := p1103_T2(any(p1103_T2(+id[p1103_T2](p1103_T2(1)))).(p1103_T2))
_ = v27
_ = v27
p1103_f16(id[int64](int64(-69)) << (id[int32](int32(0)) & 63) >> (uint64(id[int32](int32(2147483647))) & 71), float64(float32(id[float32](float32(-1e30)) + float32(-2.25))))
out("1103.7", v27, p1103_G20, s22)
out("1103.8", p1103_g28(id[uintptr](uintptr(1)), -id[uintptr](uintptr(18446744073709551614)), id[int](int(3)) * int(0b111111)))
out("1103.9", p1103_g28(id[int](int(0x1d)) &^ int(-6086334752071990227), int(9223372036854775806), id[int](int(3)) &^ int(0)))
out("1103.10", p1103_g28(id[uint64](uint64(13919316792976234603)) &^ uint64(76), min(id[uint64](uint64(18446744073709551615)), uint64(3), id[uint64](uint64(1)) * uint64(0)), id[int](int(9223372036854775807)) &^ int(3)))
const k29 = ((0 / 1.1) >> 78)
out("1103.11", uint16(k29), uint16(((0 / 1.1) >> 78)), uint64(k29), uint64(((0 / 1.1) >> 78)), int16(k29), int32(k29), float32(k29), float64(k29), complex128(complex(k29, 1)), complex128(k29 + 2i), k29 == (675653990936 / 1e10))
const (
K30 = 1 - iota
_
K31
K32
)
out("1103.12", K30, K31, K32, fmt.Sprintf("%T", K31))
v33 := ([]bool{p1103_T2(0o0) > v27 || (any(p1103_T1((p1103_T1{true, "\u00e9", ([3]int{int(9223372036854775807), int(9223372036854775807)}), ([4]float32{0: float32(-7.75)})})))) != (any(float32(float32(1.0000001)))), !(v27 <= v27), (int(id[int32](int32(0))) >= (id[int](int(9223372036854775806)) << (id[uint64](uint64(18446744073709551615)) & 71)))})
_ = v33
_ = v33
out("1103.13", v33, p1103_G20, p1103_G19, s22, v27)
}

// program 1259
type p1259_T1 int8

func p1259_f2(a3 [1]int8) uintptr {
a3 = ([1]int8{})
for v4, v5 := uint8(0), uint8(6); v4 < v5; v4, v5 = v4+1, v5-1 {
a3[0], a3 = int8(1<<(any(uint(uint(31))).(uint)&63)), ([1]int8{})
v7 := p1259_T1(p1259_T1(f2i([...]float64{float64(1.0000001), float64(0), float64(0)}[v5%3])) % 2)
_ = v7
_ = v7
for v8 := int(0); v8 < 3; v8++ {
for v10 := int(0); v10 < 5; v10++ {
a3[uint(v8)%1] -= ((a3[0] - a3[0]) / (-1))
a3[0] %= (a3[uint(v8)%1] - a3[0] ^ int8(v7)) | 1
a3[uint(v7)%1] = a3[0]
}
for v12, v13 := range string(cut(string(string(func(s14 string, n uint) string { return s14[n%uint(len(s14)+1):] }("\xc3\xc3", id[uint](uint('6')))) + string(rune(id[int32](int32(0x7ffffffe))))))) {
_, _ = v12, v13
a3[0] -= int8(a3[v4%1])
}
{
if ((([2]uint8{v4})) == (([2]uint8{v5}))) {
a3[0] &^= ^a3[0] & a3[0]
goto L17
}
{
v8 := true
_ = v8
_ = v8
v7 *= v7
}
L17:
;
}
}
}
a3 = a3
for v19 := int(0); v19 < 4; v19++ {
var v21 p1259_T1 = p1259_T1(id[uintptr](uintptr(0b1111111111111111111111111111111111111111111111111111111111111111)) / 10 / (uintptr(id[int16](int16(-60))) | 1))
_ = v21
}
return uintptr(id[int](int(3))) - (id[uintptr](uintptr(2)) ^ uintptr(2))
}

func p1259_f22() (string, float32) {
c23, c24 := make(chan int, 1), make(chan string, 1)
_, _ = c23, c24
var n25 chan int
_ = n25
close(c23)
c24 <- "q"
L27:
for i26 := 0; ; i26++ {
select {
case <-c23:
c23 = nil
case x := <-c24:
_ = x
default:
break L27
}
if i26 > 5 { break }
}
out("1259.1", len(c24))
try("1259.3", func() {
x := [4]int{1, 2, 3, 4}
_ = x
p := &x
_ = p
i := (-(id[int](int(9223372036854775807)) &^ int(0o1))) % 6
_ = i
out("1259.2", x[i])
})
return string(cut(string((string(func(s28 string, n uint) string { return s28[n%uint(len(s28)+1):] }("\xc3", id[uint](uint(0)))) + string(cut(fmt.Sprint(false))))))), float32(16777217)
}

func p1259_main() {
x29 := int16(id[int16](int16(2)) & int16('L'))
_ = x29
for _, n := range []uint{0, 1, 7, 8, 31, 32, 63, 64, 65} {
out("1259.4", x29<<n, x29>>n, int16(1)<<n - 1, ^x29>>n)
}
for v30, v31 := range string(cut(fmt.Sprint(float32((id[float32](float32(0)) + float32(0.5)))))) {
out("1259.5", v30, v31)
v31 = func() int32 { if tr("1259.6", !true) { return v31 >> (id[int](int(-9223372036854775808)) & 127) >> ((id[int16](int16(3)) / (-1)) & 127) }; return int32(1<<(id[uint](uint(93))&63)) << (id[uint64](uint64(0)) >> id[uint32](uint32(0)) & 71) }()
v31, v31 = v31, v31
}
var v33 *uint64 = ptrto(uint64(id[uint64](uint64(7244536252863914339)) / 16 / (uint64(id[uint32](uint32(24))) | 1)))
_ = v33
try("1259.8", func() {
for i := range func(y func(int) bool) { y(1); y(2) } {
out("1259.7", i)
break
}
})
}

// program 1299
type p1299_T1 struct {
	F0 [2]float32
	F1 bool
	F2 string
	F3 [4]uint32
}

type p1299_T2 int16

type p1299_T3 struct {
	F0 [1]float64
	F1 uintptr
}

func p1299_f4(a5 uint16, a6 p1299_T3) bool {
a6.F0 = ([1]float64{float64(float64(a6.F0[0] - a6.F0[a5%1]) * a6.F0[0])})
a6.F0 = ([1]float64{})
return (id[int](int(2)) << 31) > int(1<<(id[uint](uint(18446744073709551615))&7))
}

func p1299_f7(a8 bool, a9 bool, a10 int) (r11 [3]int) {
v12 := float64(max([...]float64{float64(id[int8](int8(0))), min(id[float64](float64(1e-3)), float64(1.0000001))}[uint(a10)%2], float64(float64((id[float64](float64(1e10)) * float64(0.5))) + float64(id[float64](float64(-1e30)) * float64(0.1)))))
_ = v12
_ = v12
var v13 int64 = int64(len(id[string]("\"0"))) - ([...]int64{int64(9223372036854775807), int64(1)}[uint(a10)%2] * (id[int64](int64(0x0)) % (id[int64](int64(-71)) | 1)))
_ = v13
a8 = a9
w14 := 0
_ = w14
for w14 < 2 {
w14++
switch {
case a9:
case func() bool { if a9 || a9 { return a9 && a9 }; return a8 && false }():
case int32(1) >= int32(id[int32](int32(2147483646))):
case any(bool(a8 || a8)).(bool):
a8 = a8
if (!a8) {
break
}
default:
if (!(id[string]("") > "\n")) {
continue
}
r11[uint(w14)%3]++
}
}
return
}

func p1299_f16(a17 string, a18 int) p1299_T1 {
a17 = " "
a17 = a17
a18 &^= [...]int{a18 - a18, int(a18)}[uint(a18)%2]
a17 = a17
a18 = -any(int(int(len(a17)))).(int)
return (p1299_T1{func() [2]float32 { if true { return ([2]float32{float32(16777217)}) }; return ([2]float32{float32(-1e30)}) }(), false, string(cut(string((a17 + "00")))), ([4]uint32{})})
}

func p1299_f19(a20 uint64) ([3]int8, int) {
a20 ^= (a20 / 18446744073709551615) ^ a20
a20 = a20 ^ uint64(len(id[string]("xyz\xed\xa0\x800"))) >> ((a20 + a20) & 71)
return ([3]int8{1: int8(-128)}), +(id[int](int(176448824297321387)) + int(3))
}

func p1299_f21(a22 []p1299_T1, a23 []bool)  {
v24 := ([3]int64)(([3]int64{0: id[int64](int64(3)) & int64(9223372036854775806)}))
_ = v24
p25 := &v24
_ = p25
p26 := &p25
_ = p26
**p26 = v24
out("1299.2", v24, *p25)
*p26 = new([3]int64)
out("1299.3", p25 == &v24, *p25, *p25 == v24)
*p25, *p26 = v24, &v24
out("1299.4", *p25, p25 == *p26)
p26f := &p25[0]
_ = p26f
*p26f = v24[0]
out("1299.5", v24)
switch ((id[uint16](uint16(65534)) & 3)) {
case 1, 3:
default:
var f27, g28 func(int) int
f27 = func(n int) int { if n <= 0 { return 5 }; return g28(n-1) + n }
g28 = func(n int) int { if n <= 0 { return 9 }; return f27(n-1) * 2 }
m29 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m29
out("1299.6", f27(3), m29["sum"](1, 2, id[int](int(3)) & int(0)), m29["n"](), m29["n"]([]int{1, 2}...), m29["x"] == nil)
}
}

type p1299_M32 int

func (m p1299_M32) Val(x int) p1299_M32 { return p1299_M32((x + any(int(x)).(int))) }

func (m *p1299_M32) Inc() *p1299_M32 {
	*m += 3
	return m
}

func (m *p1299_M32) Do(x int) { v := *m; { m := v; _ = m; *(&v) = p1299_M32(^int(int(m))) }; *m = v }

func (m p1299_M32) String() string { return fmt.Sprintf("<%d>", int(m)) }

func p1299_main() {
w30 := 0
_ = w30
for w30 < 3 {
w30++
func() {
defer func() { out("1299.7", recover()) }()
defer func() { func() { out("1299.8", recover()) }() }()
panic(w30)
}()
p1299_f21(([]p1299_T1{(p1299_T1{F1: true, F2: "aa\xe4\xb8", F0: ([2]float32{})}), (p1299_T1{([2]float32{}), false, "\n\xe4\xb8", ([4]uint32{uint32(1)})}), (p1299_T1{F0: ([2]float32{float32(0.5), float32(0.1)}), F2: "bc\n\n"})}), ([]bool{}))
}
m33 := p1299_M32(id[int](int(-8434967883215502906)) + int(-8342297709469113465))
_ = m33
g34, h35 := m33.Val, m33.Inc
_, _ = g34, h35
var i36 any = m33
m33.Inc().Inc()
h35()
m33.Do(id[int](int(0x7ffffffffffffffe)) << (id[int8](int8(-113)) & 7))
out("1299.9", m33, g34(2), i36, i36 == any(m33), i36.(p1299_M32).Val(1))
out("1299.10", (*p1299_M32).Inc(&m33) == &m33)
out("1299.11", m33)
for _, f := range []func(int) p1299_M32{m33.Val, i36.(p1299_M32).Val} {
m33++
out("1299.12", f(1))
}
{
defer func(f func(int) p1299_M32) { out("1299.13", f(1)) }(m33.Val)
m33--
}
out("1299.14", min(id[string]("\xed\xa0\x80bc\xed\xa0\x80"), "\" \n\xc3", string(rune(65)), string(rune(128512))), max(id[string]("\xed\xa0\x80bc\xed\xa0\x80"), "\" \n\xc3", string(rune(65)), string(rune(128512))))
z38 := complex(float32(-6), float32(-5))
_ = z38
z38 = z38*z38 + 9 - 3i
out("1299.15", z38, real(z38), imag(z38), z38 == z38, -z38)
func() {
defer func() { out("1299.16", recover()) }()
func() {
defer func() { x := recover(); out("1299.17", x); panic(fmt.Sprint(x, "!")) }()
panic(int(id[uint16](uint16(65534))))
}()
}()
p1299_f21(([]p1299_T1{(p1299_T1{F0: ([2]float32{float32(1.0000001), float32(16777217)}), F1: false}), (p1299_T1{F1: false, F3: ([4]uint32{3: uint32(0o137)}), F2: "\xff\xe4\xb8é\""}), tr("1299.18", (p1299_T1{([2]float32{float32(16777217)}), false, "\xff\xc3", ([4]uint32{0: uint32(3)})}))}), ([]bool)(nil))
f40 := func(a39 [4]string) p1299_T2 {
func() {
defer func() { out("1299.19", recover()) }()
defer func() { func() { out("1299.20", recover()) }() }()
panic(int(len(a39[3])))
}()
return p1299_T2(1<<(id[uint](uint(18446744073709551614)) << 7&7))
}
v41 := f40(([4]string{"\xff\xe4\xb8"}))
_ = v41
_ = v41
out("1299.21", v41)
v42, v43 := p1299_f19(uint64(3))
_, _ = v42, v43
_, _ = v42, v43
out("1299.22", v42, v43)
w44 := 0
_ = w44
for {
w44++
if w44 > 2 {
break
}
v46 := p1299_T1((p1299_T1{F2: string(func(s49 string, n uint) string { return s49[n%uint(len(s49)+1):] }("bc", id[uint](uint(17052595294952107085)))), F3: ([4]uint32{uint32(0o0), uint32(0x48), uint32(3)}), F1: (false != false), F0: ([2]float32{0: float32(-1e30)})}))
_ = v46
p47 := &v46
_ = p47
p48 := &p47
_ = p48
**p48 = (p1299_T1{v46.F0, v46.F1, v46.F2, v46.F3})
out("1299.23", v46, *p47)
*p48 = new(p1299_T1)
out("1299.24", p47 == &v46, *p47, *p47 == v46)
*p47, *p48 = v46, &v46
out("1299.25", *p47, p47 == *p48)
p48f := &p47.F3
_ = p48f
*p48f = ([4]uint32{v46.F3[uint(v43)%4], uint32(1)})
out("1299.26", v46)
v42[uint(v41)%3], v42[1] = int8(3), v42[uint(v41)%3]
v41 = ^(v41 << (id[int](int(9223372036854775807)) & 7) % (-1))
}
out("1299.27", v43, v42, v41)
}

func main() {
	run(22, p22_main)
	run(28, p28_main)
	run(56, p56_main)
	run(63, p63_main)
	run(84, p84_main)
	run(100, p100_main)
	run(108, p108_main)
	run(120, p120_main)
	run(128, p128_main)
	run(262, p262_main)
	run(311, p311_main)
	run(330, p330_main)
	run(351, p351_main)
	run(555, p555_main)
	run(590, p590_main)
	run(642, p642_main)
	run(647, p647_main)
	run(725, p725_main)
	run(784, p784_main)
	run(897, p897_main)
	run(960, p960_main)
	run(961, p961_main)
	run(994, p994_main)
	run(1004, p1004_main)
	run(1010, p1010_main)
	run(1042, p1042_main)
	run(1060, p1060_main)
	run(1103, p1103_main)
	run(1259, p1259_main)
	run(1299, p1299_main)
}
