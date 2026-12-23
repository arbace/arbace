package main

import (
	"errors"
	"fmt"
	"math"
	"os"
	"runtime"
	"sort"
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
var _ = sort.Ints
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

type byString []struct {
	k string
	i int
}

func (s byString) Len() int { return len(s) }
func (s byString) Less(i, j int) bool { return s[i].k < s[j].k || s[i].k == s[j].k && s[i].i < s[j].i }
func (s byString) Swap(i, j int) { s[i], s[j] = s[j], s[i] }

type byInt []struct {
	k int
	i int
}

func (s byInt) Len() int { return len(s) }
func (s byInt) Less(i, j int) bool { return s[i].k < s[j].k || s[i].k == s[j].k && s[i].i < s[j].i }
func (s byInt) Swap(i, j int) { s[i], s[j] = s[j], s[i] }

type byUint8 []struct {
	k uint8
	i int
}

func (s byUint8) Len() int { return len(s) }
func (s byUint8) Less(i, j int) bool { return s[i].k < s[j].k || s[i].k == s[j].k && s[i].i < s[j].i }
func (s byUint8) Swap(i, j int) { s[i], s[j] = s[j], s[i] }

type byFloat32 []struct {
	k float32
	i int
}

func (s byFloat32) Len() int { return len(s) }
func (s byFloat32) Less(i, j int) bool { return s[i].k < s[j].k || s[i].k == s[j].k && s[i].i < s[j].i }
func (s byFloat32) Swap(i, j int) { s[i], s[j] = s[j], s[i] }

// program 26
type p26_T1 struct {
	F0 [2]int16
	F1 [1]int16
	F2 [2]int64
	F3 string
}

func p26_f2() int {
v3 := ([1]int{-func() int { if false { return int(0) }; return int(-9223372036854775808) }()})
_ = v3
_ = v3
v3 = ([1]int{})
switch {
case !(false == false):
case func() bool { if (([3]bool{false, false, false})) != (([3]bool{true})) { return (true || false) }; return true }():
v3 = v3
default:
if (((p26_T1{([2]int16{int16(32766)}), ([1]int16{}), ([2]int64{}), "0"})) != ((p26_T1{([2]int16{1: int16(-32768)}), ([1]int16{}), ([2]int64{int64(1)}), "\"\x00"}))) {
break
}
v4 := (p26_T1{([2]int16{int16(1)}), ([1]int16{}), ([2]int64{}), "\xff\xc3"})
_ = v4
_ = v4
}
v5 := ([4]bool{})
_ = v5
_ = v5
return v3[0]
}

func p26_f6() float64 {
var fs7 []func() int
for i8 := 0; i8 < 4; i8++ {
fs7 = append(fs7, func() int { i8 += 1; return i8 })
if i8 == 1 { i8++; continue }
}
for n, f := range fs7 {
out("26.1", n, f(), f())
}
s9 := []int16{int16(-32768), int16(id[uint32](uint32(1))), id[int16](int16(3)) * int16(-32768), id[int16](int16(2)) | int16(0)}
_ = s9
s10 := s9[3:4]
_ = s10
out("26.2", s10, len(s10), cap(s10))
s9[0] = int16(1<<(id[uint](uint(10061007726514774426))&7))
out("26.3", [1]int16(s9[:1]), *(*[1]int16)(s9))
out("26.4", s9, s10, len(s10), cap(s10))
s11 := append([]int16(nil), s10...)
_ = s11
_ = s11
v12 := ([][1]string{([1]string{"\xc3"})})
_ = v12
_ = v12
return float64(1e-3)
}

func p26_main() {
c13, c14 := make(chan int, 1), make(chan string, 1)
_, _ = c13, c14
var n15 chan int
_ = n15
select {
case n15 <- 1:
case x := <-c13:
out("26.5", x)
default:
out("26.6", "none")
}
v16 := (p26_T1{F3: string(rune(id[int32](int32(3)) | int32(2147483646)))})
_ = v16
_ = v16
out("26.7", v16)
for v17, v18 := range string([]byte(any(string(v16.F3)).(string))) {
out("26.8", v17, v18)
var v20 string
_ = v20
}
out("26.9", v16)
}

// program 28
type p28_T1 struct {
	F0 [2]bool
	F1 [4]string
}

type p28_T2 struct {
	F0 int
	F1 int8
	F2 bool
}

type p28_T3 struct {
	F0 uint16
	F1 p28_T1
	F2 int32
	F3 [2]int
}

func p28_f4(a5 [2]bool, a6 p28_T2, a7 [2]int32) uint {
for v8 := range 3 {
_ = v8
var v10 p28_T2 = (p28_T2{a6.F0 ^ int(id[uint](uint(18446744073709551615))), a6.F1 << (v8 & 7), ((p28_T1{a5, ([4]string{"世xyz", "\xff", "0\U0001F600\"\x00"})})) == ((p28_T1{F1: ([4]string{"", "", "\x00\u00e9bc\u00e9", "世\txyz "}), F0: a5}))})
_ = v10
}
a6.F0, a6.F0 = a6.F0, a6.F0
return max(id[uint](uint(1)), uint(0b1111111111111111111111111111111111111111111111111111111111111110), uint(2)) &^ (id[uint](uint(2)) << 0)
}

func p28_f11() p28_T2 {
s12 := []int{5, 6, 7, 8}
_ = s12
out("28.3", s12[tr("28.1", 1):2+1], append(s12[:1:1+1], tr("28.2", 1)))
c13, d14 := make(chan int), make(chan int)
_, _ = c13, d14
go func() { for i := range 4 { c13 <- i }; close(c13) }()
go func() { for x := range c13 { d14 <- x*x + 7 }; close(d14) }()
for x := range d14 {
out("28.4", x)
}
return (p28_T2{int(0o777777777777777777776), int8(-128), false})
}

type p28_E21 struct{ code int }

func (e *p28_E21) Error() string { return fmt.Sprint("e", e.code) }

type p28_E22 struct {
	w error
	n string
}

func (e p28_E22) Error() string { return e.n + ": " + e.w.Error() }

func (e p28_E22) Unwrap() error { return e.w }

func p28_main() {
for v15 := int(0); v15 < 5; v15++ {
var v17 []p28_T1
_ = v17
}
m18 := map[int]int{}
_ = m18
m18[tr("28.5", 0)] = tr("28.6", 2)
m18[tr("28.7", 1)] += tr("28.8", 0)
out("28.9", m18)
v19 := ([2]bool{})
_ = v19
_ = v19
s20 := []int{5, 6, 7, 8}
_ = s20
out("28.12", s20[tr("28.10", 0):2+1], append(s20[:1:1+1], tr("28.11", 2)))
e23 := error(&p28_E21{2})
_ = e23
e24 := error(p28_E22{e23, "w"})
_ = e24
e25 := fmt.Errorf("f %w", e23)
_ = e25
var e26 *p28_E21
var e27 p28_E22
out("28.13", errors.Is(e25, e23), errors.Is(e23, e25), e23 == e23, errors.Is(e25, &p28_E21{1}))
ok28 := errors.As(e25, &e26)
_ = ok28
ok29 := errors.As(e25, &e27)
_ = ok29
out("28.14", ok28, ok29, e26.code, e27.n, e25.Error(), errors.Unwrap(e24) == e23)
try("28.15", func() { panic(e25) })
try("28.16", func() { var e *p28_E21; var x error = e; out("28.17", x == nil, e == nil); _ = x.Error() })
out("28.18", v19)
var f30, g31 func(int) int
f30 = func(n int) int { if n <= 0 { return 7 }; return g31(n-1) + n }
g31 = func(n int) int { if n <= 0 { return 7 }; return f30(n-1) * 2 }
m32 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m32
out("28.19", f30(1), m32["sum"](1, 2, int(id[int](int(0b11)))), m32["n"](), m32["n"]([]int{1, 2}...), m32["x"] == nil)
out("28.20", v19)
}

// program 104
type p104_T1 struct {
	F0 int64
	F1 [][2]bool
	F2 bool
}

type p104_T2 struct {
	F0 [2]string
}

func p104_f3(a4 int32, a5 p104_T2) (r6 uint64) {
switch ((r6 & 3)) {
case 0:
fallthrough
case 2, uint64(len(a5.F0[0])):
a4 /= any(int32(a4 + a4)).(int32) | 1
}
var v7 float32 = float32((float32(float32(id[uint32](uint32(3))) / min(id[float32](float32(1.0000001)), float32(-1e30))) * float32(float32(id[float32](float32(0)) * float32(1.0000001)) / min(id[float32](float32(0x1.8p1)), float32(0.1)))))
_ = v7
a5.F0[0] = string(cut(string(func() string { if false { return string([]byte(a5.F0[uint(a4)%2])) }; return string(cut(string(a5.F0[r6%2] + ""))) }() + a5.F0[r6%2])))
var v8 float64 = float64(min(float64(a4), float64(0.5)) * float64(float64(id[float64](float64(1e10)) - float64(16777217)) / [...]float64{float64(1e-3), float64(0x1.8p1), float64(1e-3)}[r6%3]))
_ = v8
return
}

func p104_f9(a10 int16, a11 uint16)  {
v12 := (p104_T2{})
_ = v12
_ = v12
out("104.1", min(float32((id[float32](float32(-7.75)) + float32(16777217))), float32(id[float32](float32(16777217)) * float32(0.5)), float32(id[float32](float32(-2.25)) / id[float32](float32(1.0000001))), float32(id[uint8](uint8(51)))), max(float32((id[float32](float32(-7.75)) + float32(16777217))), float32(id[float32](float32(16777217)) * float32(0.5)), float32(id[float32](float32(-2.25)) / id[float32](float32(1.0000001))), float32(id[uint8](uint8(51)))))
z13 := complex(float64(7), float64(-6))
_ = z13
z13 = z13*z13 + 5 - 3i
out("104.2", z13, real(z13), imag(z13), z13 == z13, -z13)
}

var p104_G14 p104_T2 = (p104_T2{F0: ([2]string{})})

var p104_G15 [][3]string = ([][3]string{})

var p104_G16 int = int(id[uintptr](uintptr(3)) >> 65)

type p104_C18 interface {
	~uint8
	Next() string
}

type p104_N19 uint8

func (n p104_N19) Next() string { return strconv.Itoa(int(n&15) + 1) }

func p104_m20[T p104_C18](xs ...T) (s string, m T) {
	for i, x := range xs {
		s += x.Next()
		if i == 0 || x > m {
			m = x
		}
	}
	return
}

type p104_B21[T any] struct {
	V T
	n int
}

func (b *p104_B21[T]) Set(v T) *p104_B21[T] {
	b.V, b.n = v, b.n+1
	return b
}

func (b p104_B21[T]) Zero() (z T, same bool) { return z, any(z) == any(b.V) }

type p104_W22 struct {
	p104_B21[int]
	o *p104_B21[string]
}

func p104_a23[T any, R integer](init R, step func(R, T) R) func(T) R {
	acc := init
	return func(x T) R {
		acc = step(acc, x)
		return acc
	}
}

type p104_N31 int8

type p104_S32 struct {
	A p104_N31
	b p104_T2
	C []p104_N31
	D map[string]p104_N31
	E any
	F *int
}

type p104_I33 struct{ x int }

func (i p104_I33) String() string { return fmt.Sprintf("<%d>", i.x) }

type p104_I35 interface{ Area(int) int }

type p104_A36 struct{ w, h int }

func (a p104_A36) Area(k int) int { return a.w*a.h + k }

type p104_B37 struct{ r []int }

func (b *p104_B37) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p104_F38 func(int) int

func (f p104_F38) Area(k int) int { return f(k) * 2 }

type p104_M53 uint8

func (m p104_M53) Val(x uint8) p104_M53 { return p104_M53([...]uint8{max(x, uint8(0)), x + uint8(m), x >> id[uint](uint(3))}[x%3]) }

func (m *p104_M53) Inc() *p104_M53 {
	*m += 3
	return m
}

func (m *p104_M53) Do(x uint8) { v := *m; { m := v; _ = m; *(&v) = p104_M53(uint8(id[int64](int64(9223372036854775807)) << id[uint32](uint32(0x0)))) }; *m = v }

func p104_main() {
f17 := func() float64 {
w24 := p104_W22{o: &p104_B21[string]{}}
_ = w24
w24.Set(p104_G16).Set(p104_G16 << 15)
w24.o.Set(string(func(s26 string, n uint) string { return s26[n%uint(len(s26)+1):] }(p104_G14.F0[uint(p104_G16)%2], id[uint](uint(0)))))
out("104.3", w24.V, w24.n, w24.o.V, *w24.o, fmt.Sprintf("%T", w24.p104_B21))
out("104.4", fmt.Sprint(p104_m20(p104_N19(uint8(2)), p104_N19(3), p104_N19(4))))
{
z, same := w24.Zero()
_, _ = z, same
out("104.5", z, same)
}
g25 := p104_a23(uint8(id[uintptr](uintptr(0o1332442016530400260021))), func(a uint8, b float32) uint8 { return a + uint8(len(fmt.Sprint(b))) })
_ = g25
out("104.6", g25(float32(id[uint8](uint8(255)))))
out("104.7", g25(float32(1e10)))
return max(any(float64(float64(0))).(float64), float64(3))
}
v27 := f17()
_ = v27
_ = v27
out("104.8", v27)
out("104.9", v27, p104_G16, p104_G14)
var fs28 []func() int
for i29, j30 := 0, 10; i29 < j30; i29, j30 = i29+2, j30-1 {
p := &i29
_ = p
fs28 = append(fs28, func() int { i29 += 7; return i29 })
fs28 = append(fs28, func() int { j30 += 7; return j30 })
*p++
}
for n, f := range fs28 {
out("104.10", n, f(), f())
}
p104_f9(int16(-32768), max((id[uint16](uint16(0o117)) | uint16(3)), id[uint16](uint16(27457)) &^ uint16(2)))
v34 := p104_S32{p104_N31(id[int8](int8(-49)) & int8(0)), p104_G14, []p104_N31{1, 2}, map[string]p104_N31{"k": 3}, error(nil), nil}
_ = v34
fmt.Printf("%s %v\n", "104.11", v34)
fmt.Printf("%s %#v\n", "104.12", v34)
fmt.Printf("%s %T %T %T %T\n", "104.13", v34.A, v34.C, v34.D, v34.E)
fmt.Printf("%s %v\n", "104.14", [2]error{})
x39 := []p104_I35{p104_A36{7, 8}, &p104_B37{}, (*p104_B37)(nil), p104_F38(func(k int) int { return k + 8 }), nil}
_ = x39
for i, x40 := range x39 {
switch y := x40.(type) {
case nil:
out("104.15", i, y == nil)
case p104_A36:
y.w++
out("104.16", i, y.w, y.Area(1), x40.Area(1), x40 == p104_I35(p104_A36{1, 2}))
case *p104_B37:
out("104.17", i, y == nil, x40 == nil, y.Area(2), x40.Area(3), x40 == x40)
default:
out("104.18", i, x40.Area(4))
}
}
try("104.19", func() { out("104.20", x39[3] == x39[2]) })
_, o41 := any(p104_A36{}).(p104_I35)
_, _ = 0, o41
out("104.21", o41)
f44 := func(a42 p104_T2, a43 bool) string {
v45 := p104_T2(p104_G14)
_ = v45
p46 := &v45
_ = p46
p47 := &p46
_ = p47
**p47 = v45
out("104.22", v45, *p46)
*p47 = new(p104_T2)
out("104.23", p46 == &v45, *p46, *p46 == v45)
*p46, *p47 = (p104_T2{p104_G14.F0}), &v45
out("104.24", *p46, p46 == *p47)
p47f := &p46.F0
_ = p47f
*p47f = ([2]string{0: p104_G14.F0[0]})
out("104.25", v45)
v27 += v27
return a42.F0[uint(p104_G16)%2]
}
v48 := f44((p104_T2{([2]string{"a0 \xe4\xb8", p104_G14.F0[uint(p104_G16)%2]})}), (([4]float32{})) == (([4]float32{})))
_ = v48
_ = v48
out("104.26", v48)
v49 := f44((p104_T2{F0: p104_G14.F0}), ((id[int8](int8(-128)) >= int8(2)) == false))
_ = v49
_ = v49
out("104.27", v49)
v50 := int(int(id[int32](int32(2147483646)) >> (id[int32](int32(2)) & 63) & (id[int32](int32(3)) &^ int32(2147483646))))
_ = v50
_ = v50
c51, d52 := make(chan int), make(chan int)
_, _ = c51, d52
go func() { for i := range 3 { c51 <- i }; close(c51) }()
go func() { for x := range c51 { d52 <- x*x + 3 }; close(d52) }()
for x := range d52 {
out("104.28", x)
}
m54 := p104_M53(id[uint8](uint8('M')) - uint8(255))
_ = m54
g55, h56 := m54.Val, m54.Inc
_, _ = g55, h56
var i57 any = m54
m54.Inc().Inc()
h56()
m54.Do(max(id[uint8](uint8(25)), uint8(1)))
out("104.29", m54, g55(2), i57, i57 == any(m54), i57.(p104_M53).Val(1))
out("104.30", (*p104_M53).Inc(&m54) == &m54)
out("104.31", m54)
for _, f := range []func(uint8) p104_M53{m54.Val, m54.Val} {
m54++
out("104.32", f(1))
}
{
defer func(f func(uint8) p104_M53) { out("104.33", f(1)) }(m54.Val)
m54--
}
out("104.34", v49, p104_G15, v27, v48, p104_G16, p104_G14)
}

// program 120
type p120_T1 float32

type p120_T2 int8

type p120_T3 struct {
	F0 p120_T2
}

type p120_T4 uint64

func p120_f5() (r6 p120_T1) {
var v7 string = "00a"
_ = v7
v7 = string(cut(string((v7 + v7))))
if v8 := bool(false); v8 == v8 && (!((([3]string{v7, v7})) == (([3]string{v7, v7, v7})))) {
g9 := 0
_ = g9
L10:
g9++
{
v11 := float64(float64(-float32(id[float32](float32(1)) / id[float32](float32(-2.25)))))
_ = v11
_ = v11
}
if g9 < 2 {
goto L10
}
v7 = string(cut(string(string(cut(string(string(func(s12 string, n uint) string { return s12[n%uint(len(s12)+1):] }(v7, id[uint](uint(39)))) + func() string { if v8 { return v7 }; return v7 }()))) + func() string { if v8 || v8 { return v7 }; return string(cut(fmt.Sprint(uint64(3)))) }())))
r6 = r6
}
r6 = -p120_T1(uint(id[p120_T2](p120_T2(-128))))
r6 = r6
return r6
}

func p120_f13(a14 uint8, a15 string) bool {
a14 = a14
a15 = string(cut(string(string([]rune(a15)) + string(cut(fmt.Sprint(id[int32](int32(2147483646)) - int32(2147483647)))))))
v16 := ([4]float64{float64(float64(id[float64](float64(1e10)) * float64(-7.75)) - float64(id[float64](float64(-1e30)) + float64(1.0000001))), float64((id[uintptr](uintptr(0)) & uintptr(1)))})
_ = v16
_ = v16
a15 = string(cut(string(a15 + a15)))
return true
}

func p120_f17(a18 []p120_T4, a19 uint32, a20 int64) (r21 [][4]int16) {
for v22, v23 := range a18 {
_, _ = v22, v23
w25 := make(chan chan int)
_ = w25
go func() { for c := range w25 { v := <-c; c <- v * v } }()
for i := range 2 {
c := make(chan int)
_ = c
w25 <- c
c <- i
out("120.1", i, <-c)
}
close(w25)
d27 := make(chan string, 4)
_ = d27
go func() {
defer close(d27)
defer func() { d27 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d27 <- "inner" }(); return }()
d27 <- "after"
}()
for x := range d27 { out("120.2", x) }
}
out("120.3", min(float64(id[float64](float64(0.1)) + float64(-2.25)), float64(id[float64](float64(3)) * float64(-1e30)), float64(0x1.8p1)), max(float64(id[float64](float64(0.1)) + float64(-2.25)), float64(id[float64](float64(3)) * float64(-1e30)), float64(0x1.8p1)))
z28 := complex(float32(2), float32(-3))
_ = z28
z28 = z28*z28 + 6 - 3i
out("120.4", z28, real(z28), imag(z28), z28 == z28, -z28)
return ([][4]int16)(nil)
}

var p120_G29 map[uint8][3]string = (map[uint8][3]string{7: ([3]string{}), 3: ([3]string{"0\xed\xa0\x80", "xyz\t ", "0"})})

var p120_G30 []p120_T3 = ([]p120_T3{(p120_T3{}), (p120_T3{p120_T2(127)}), (p120_T3{F0: p120_T2(2)})})

type p120_M54 uint

func (m p120_M54) Val(x uint) p120_M54 { return p120_M54(x) }

func (m *p120_M54) Inc() *p120_M54 {
	*m += 3
	return m
}

func (m *p120_M54) Do(x uint) { v := *m; { m := v; _ = m; *(&v) = p120_M54(uint(id[uintptr](uintptr(2)) / (id[uintptr](uintptr(16288293458877867396)) | 1))) }; *m = v }

func (m p120_M54) String() string { return fmt.Sprintf("<%d>", uint(m)) }

func p120_main() {
d31 := make(chan string, 4)
_ = d31
go func() {
defer close(d31)
defer func() { d31 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d31 <- "inner" }(); return }()
d31 <- "after"
}()
for x := range d31 { out("120.5", x) }
if tr("120.6", id[p120_T4](p120_T4(1))) > p120_T4(id[p120_T4](p120_T4(18446744073709551615))) {
out("120.7", min(-id[float32](float32(-1e30)), float32(id[float32](float32(1e-3)) / id[float32](float32(-1e30))), float32(id[float32](float32(0x1.8p1)) + float32(-7.75)), max(id[float32](float32(0x1.8p1)), float32(-7.75))), max(-id[float32](float32(-1e30)), float32(id[float32](float32(1e-3)) / id[float32](float32(-1e30))), float32(id[float32](float32(0x1.8p1)) + float32(-7.75)), max(id[float32](float32(0x1.8p1)), float32(-7.75))))
z32 := complex(float32(-7), float32(-9))
_ = z32
z32 = z32*z32 + 8 - 3i
out("120.8", z32, real(z32), imag(z32), z32 == z32, -z32)
g33 := 0
_ = g33
L34:
g33++
{
v35 := p120_f17(([]p120_T4{id[p120_T4](p120_T4(0x3)) - p120_T4('6'), id[p120_T4](p120_T4(80)) & p120_T4(0b10), (id[p120_T4](p120_T4(18446744073709551614)) &^ p120_T4(1)), (id[p120_T4](p120_T4(1)) >> (id[int32](int32(2)) & 7))}), id[uint32](uint32(1)) << 7 | any(uint32(uint32(0))).(uint32), int64(len(string(rune(id[int32](int32(0b1)))))))
_ = v35
_ = v35
out("120.9", v35)
p120_G30 = p120_G30
a36 := [2]uint16{id[uint16](uint16(3)) >> 7, max(id[uint16](uint16(0b1100)), uint16(1))}
_ = a36
a37, p38 := a36, &a36
_, _ = a37, p38
for i, x := range a36 {
a36[(i+1)%2] = x
}
out("120.10", a36, a37, a36 == a37, *p38 == a36)
for i, x := range p38 {
p38[(i+1)%2] = x
}
out("120.11", a36, len(p38))
func(x [2]uint16) { x[0] = min(id[uint16](uint16(0)), uint16(58283), id[uint16](uint16(65534)) >> (id[int64](int64(1)) & 63)); out("120.12", x) }(a36)
out("120.13", a36)
g39 := [2][2]uint16{a37, *p38}
_ = g39
g39[1][0], g39[0] = g39[0][1], g39[1]
out("120.14", g39)
}
if g33 < 2 {
goto L34
}
} else if (p120_T1(id[p120_T1](p120_T1(3)) + p120_T1(-2.25)) > p120_T1(id[uint](uint(0)))) {
v40 := uint16((id[uint16](uint16(0)) - uint16(2)) / 10)
_ = v40
p41 := &v40
_ = p41
p42 := &p41
_ = p42
**p42 = v40 - uint16(0x0)
out("120.15", v40, *p41)
*p42 = new(uint16)
out("120.16", p41 == &v40, *p41, *p41 == v40)
*p41, *p42 = uint16(id[uint64](uint64(1))), &v40
out("120.17", *p41, p41 == *p42)
func() {
defer func() { out("120.18", recover()) }()
defer func() { func() { out("120.19", recover()) }() }()
panic(func() int { if true { return int(0b11) }; return int(9223372036854775806) }())
}()
} else {
type T43 struct {
A int
B float32
C struct{ D, E int8 }
}
l44 := T43{A: -id[int](int(0)), B: max(id[float32](float32(0.1)), float32(-1e30))}
_ = l44
l45 := l44
_ = l45
l45.C.D, l45.C.E = 5, l45.C.D
out("120.20", l44 == l45, l44, l45, fmt.Sprintf("%T %+v", l44, l45))
l44n := struct{ A int; B []float32 }{^id[int](int(1)), []float32{float32(1e-3)}}
_ = l44n
out("120.21", l44n)
l45p := [...]*T43{&l44, {}, nil}
_ = l45p
l45p[0].C.E = 9
out("120.22", l44.C, *l45p[1] == T43{}, l45p[2] == nil)
l45m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l45m
out("120.23", l45m)
try("120.25", func() {
x := string(rune(1114112))
_ = x
i := (int(id[uint](uint('2'))) - id[int](int(2)) << 64) & 3
_ = i
out("120.24", x[i:], x[:i])
})
try("120.28", func() {
for i := range func(y func(int) bool) { defer func() { out("120.26", fmt.Sprint(recover())) }(); y(1); y(2) } {
if i == 9 { panic("body") }
out("120.27", i)
}
})
}
s46 := []string{string(func(s49 string, n uint) string { return s49[n%uint(len(s49)+1):] }("bc0\xe4\xb8a", id[uint](uint(0)))), " xyzé", string(cut(fmt.Sprint(int(5585649335998153996)))), string(cut(string(id[string]("世世a") + "\"\xe4\xb8"))), string([]byte(id[string]("\U0001F600"))), [...]string{"xyz0", "bc"}[1]}
_ = s46
s47 := s46[1:5:6]
_ = s47
out("120.29", s47, len(s47), cap(s47))
s46[4] = string(cut(string(id[string]("xyz\xed\xa0\x80") + "\u00e90\xc3")))
out("120.30", [1]string(s46[:1]), *(*[1]string)(s46))
c50 := cap(s47)
_ = c50
s47 = append(s47, string(func(s51 string, n uint) string { return s51[n%uint(len(s51)+1):] }("bc\xff\u00e9\U0001F600", id[uint](uint(2)))))
if len(s47) > c50 {
s47 = clip(s47)
}
c52 := cap(s47)
_ = c52
s47 = append(s47, any(string("\xc3xyz\"")).(string), "")
if len(s47) > c52 {
s47 = clip(s47)
}
out("120.31", s46, s47, len(s47), cap(s47))
s48 := append([]string(nil), s47...)
_ = s48
_ = s48
x53 := int16(id[int16](int16(-32768)) % (id[int16](int16(32767)) | 1))
_ = x53
for _, n := range []uint8{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("120.32", x53<<n, x53>>n, int16(1)<<n - 1, ^x53>>n)
}
m55 := p120_M54(id[uint](uint('U')))
_ = m55
g56, h57 := m55.Val, m55.Inc
_, _ = g56, h57
var i58 any = m55
m55.Inc().Inc()
h57()
m55.Do(uint(id[uintptr](uintptr(0))))
out("120.33", m55, g56(2), i58, i58 == any(m55), i58.(p120_M54).Val(1))
out("120.34", (*p120_M54).Inc(&m55) == &m55)
out("120.35", m55)
for _, f := range []func(uint) p120_M54{m55.Val, i58.(p120_M54).Val} {
m55++
out("120.36", f(1))
}
{
defer func(f func(uint) p120_M54) { out("120.37", f(1)) }(m55.Val)
m55--
}
out("120.38", p120_G29, p120_G30, s46)
}

// program 169
type p169_T1 struct {
	F0 [3]bool
	F1 string
}

type p169_T2 uint64

type p169_T3 struct {
	F0 p169_T1
	F1 p169_T1
	F2 map[string]int
	F3 p169_T2
}

type p169_T4 struct {
	F0 p169_T1
	F1 uint
	F2 int
	F3 int
}

func p169_f5(a6 p169_T2, a7 p169_T1, a8 p169_T2) p169_T2 {
a8 = a6
var v9 [4][4]bool = ([4][4]bool{([4]bool{true || a7.F0[2]}), func() [4]bool { if a7.F0[0] { return ([4]bool{a7.F0[2]}) }; return ([4]bool{a7.F0[a6%3]}) }(), ([4]bool{2: (id[uint32](uint32(4294967295)) < uint32(0x5c))}), ([4]bool{a7.F0[a8%3], (a7.F0[2] != false), false && a7.F0[a6%3]})})
_ = v9
return (a8 & a6 >> (uint(id[int64](int64(2))) & 71))
}

type p169_N14 uint8

type p169_S15 struct {
	A p169_N14
	b string
	C []p169_N14
	D map[string]p169_N14
	E any
	F *int
}

type p169_I16 struct{ x int }

func (i p169_I16) String() string { return fmt.Sprintf("<%d>", i.x) }

func p169_f10(a11 []int) (r12 uint16, r13 uint8) {
v17 := p169_S15{p169_N14(r13), string(cut(string(id[string]("") + ""))), []p169_N14{1, 2}, map[string]p169_N14{"k": 3}, p169_N14(7), nil}
_ = v17
fmt.Printf("%s %+v\n", "169.1", v17)
fmt.Printf("%s %v\n", "169.2", v17)
fmt.Printf("%s %T %T %T %T\n", "169.3", v17.A, v17.C, v17.D, v17.E)
fmt.Printf("%s %q\n", "169.4", "\u00e9\xff\U0001F600")
s18 := id[string]("\t")
_ = s18
b19 := []byte(s18)
_ = b19
for i := range b19 { b19[i] ^= 56 }
out("169.5", s18, string(b19), len([]rune(string(b19))), []rune(s18), string(b19) < s18)
for i, c := range string(b19) {
out("169.6", i, c, string(c), string(b19)[i])
}
m21 := map[float64]int{}
_ = m21
n22 := float64(math.NaN())
_ = n22
m21[n22] = 1
m21[n22] = 2
m21[0] = id[int](int(3)) - int(9223372036854775807)
m21[float64(math.Copysign(0, -1))]++
delete(m21, n22)
n23 := 0
_ = n23
for k, v := range m21 {
if k != k {
n23 += v
}
}
_, o24 := m21[n22]
_, _ = 0, o24
out("169.7", len(m21), n23, o24, m21[0])
clear(m21)
out("169.8", len(m21))
a25 := [2]float64{n22, 1}
_ = a25
out("169.9", a25 == a25, any(a25) == any(a25), min(n22, 1), max(1, n22))
func() {
defer func() {
r := recover()
_ = r
_, a := r.(*runtime.PanicNilError)
_, _ = 0, a
e, b := r.(error)
_, _ = e, b
var re runtime.Error
out("169.10", a, b, b && errors.As(e, &re))
}()
panic(nil)
}()
const k26 = (10 ^ 7)
out("169.11", uint32(k26), int8(k26), uint64(k26), uintptr(k26), float32(k26), float64(k26), complex128(complex(k26, 1)), complex64(k26 + 2i), k26 < (3.25 * 1e10))
return
}

func p169_f27(a28 map[int]string, a29 []p169_T2, a30 p169_T2) (p169_T4, any) {
a28 = (map[int]string{})
v31 := ([1]int{})
_ = v31
_ = v31
s32 := string(cut(string("\"\U0001F600\"\xff" + string(cut(string((id[string]("\n世") + "\n\t\"é")))))))
_ = s32
b33 := []byte(s32)
_ = b33
for i := range b33 { b33[i] ^= 218 }
out("169.12", s32, string(b33), len([]rune(string(b33))), []rune(s32), string(b33) < s32)
for i, c := range string(b33) {
out("169.13", i, c, string(c), string(b33)[i])
}
var sb34 strings.Builder
for i := 3; i > 0; i-- { fmt.Fprintf(&sb34, "%d,", i) }
out("169.14", sb34.String())
try("169.16", func() {
var p *[3]int
out("169.15", len(p))
for i := range p { _ = i }
for _, v := range p { _ = v }
})
x35 := uintptr((id[uintptr](uintptr(0xffffffffffffffff)) | uintptr(18446744073709551614)) * (id[uintptr](uintptr(18446744073709551615)) << (id[int16](int16(0x3)) & 127)))
_ = x35
out("169.17", x35, int16(x35), uint32(int16(x35)), int8(uint32(int16(x35))))
out("169.18", float32(x35), float64(x35), float32(float64(x35)))
x36 := float64(x35) / 3
_ = x36
out("169.19", x36, float32(x36), float64(x36), int64(int32(f2i(float64(x36)))), uint8(f2i(float64(x36))))
return (p169_T4{(p169_T1{F0: ([3]bool{false}), F1: "\U0001F6000a"}), uint(id[uint32](uint32(1908995603))), v31[0] << (id[int8](int8(-103)) & 63), v31[0] << 1}), any(int(v31[0] << 0))
}

type p169_O45 struct {
	f  func(int) int
	gs [2]func() p169_O45
	n  int
}

func (o *p169_O45) Add(k int) int {
	o.n += k
	return o.n
}

func p169_f37(a38 int, a39 []bool, a40 map[uint8]int) (r41 uint64, r42 p169_T2) {
x43 := uint8(id[uint8](uint8(2)) - uint8(112))
_ = x43
out("169.20", x43, int32(x43), int16(int32(x43)), int(int16(int32(x43))))
out("169.21", float32(x43), float64(x43), float32(float64(x43)))
x44 := float32(x43) / 3
_ = x44
out("169.22", x44, float32(x44), float64(x44), int64(int32(f2i(float64(x44)))), uint8(f2i(float64(x44))))
o46 := p169_O45{n: 7}
_ = o46
o46.f = o46.Add
o46.gs[1] = func() p169_O45 { o46.n *= 2; return o46 }
h47 := o46.gs[1]()
_ = h47
out("169.23", h47.n, h47.gs[0] == nil)
out("169.24", h47.f(0))
out("169.25", o46.n, h47.n)
m48 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m48
k49 := []string{"p", "q"}
_ = k49
k49f := m48["j"](k49...)
_ = k49f
out("169.26", k49f())
out("169.27", k49, m48["j"]("z")())
func(f func() int) { defer func() { out("169.28", f()) }(); out("169.29", f()) }(func() int { return o46.Add(1) })
return
}

var p169_G50 p169_T1 = (p169_T1{([3]bool{false, false}), string(cut(string(id[string]("\né") + "0")))})

type p169_N53 int

type p169_S54 struct {
	A p169_N53
	b int
	C []p169_N53
	D map[string]p169_N53
	E any
	F *int
}

type p169_I55 struct{ x int }

func (i p169_I55) String() string { return fmt.Sprintf("<%d>", i.x) }

type p169_S62 struct {
	X uint
	Y [2]int8
}

func p169_main() {
p169_G50.F0 = p169_G50.F0
p169_G50.F1 += string(cut(string((" \xff\n" + p169_G50.F1))))
p169_G50.F1 = string(cut(string(p169_G50.F1)))
f52 := func(a51 string) p169_T4 {
v56 := p169_S54{p169_N53(tr("169.30", id[int](int(3)))), id[int](int(2)) &^ int(2), []p169_N53{1, 2}, map[string]p169_N53{"k": 3}, struct{ P, Q int }{1, 2}, nil}
_ = v56
fmt.Printf("%s %T\n", "169.31", v56)
fmt.Printf("%s %v\n", "169.32", v56)
fmt.Printf("%s %T %T %T %T\n", "169.33", v56.A, v56.C, v56.D, v56.E)
fmt.Printf("%s %08b\n", "169.34", v56.A)
for v57 := range seq("169.36", 2) {
_ = v57
defer out("169.35", v57)
v60, v61 := p169_f27((map[int]string{}), ([]p169_T2{id[p169_T2](p169_T2(0b11)) ^ p169_T2(0x2), ^id[p169_T2](p169_T2(47)), p169_T2(len(a51)), p169_T2(17915370040344672547)}), p169_T2(id[uint32](uint32(3636867071)) - uint32('6')))
_, _ = v60, v61
_, _ = v60, v61
out("169.37", v60, v61)
m63 := map[p169_S62][]int{}
_ = m63
m64 := map[string]p169_S62{"a": {v60.F1, [2]int8{1, 2}}}
_ = m64
m65 := map[any]map[int]uint{}
_ = m65
for i66 := range 4 {
m63[p169_S62{uint(i66 % 2), [2]int8{int8(i66), 1}}] = append(m63[p169_S62{uint(i66 % 2), [2]int8{int8(i66), 1}}], i66)
}
out("169.38", len(m63), m63[p169_S62{0, [2]int8{0, 1}}], m63[p169_S62{}] == nil, m64["a"].Y[uint(v57)%2], m64["b"].X, len(m64["b"].Y))
m65["s"] = map[int]uint{1: 2}
m65["s"][1] += 3
m65["s"][2]--
out("169.39", m65["s"], m65['a'][1], len(m65))
c67 := map[int]bool{}
_ = c67
for k68 := range 9 { c67[k68] = k68%3 == 0 }
for k68, v := range c67 { if v { delete(c67, k68) } }
out("169.40", len(c67), c67)
}
return (p169_T4{(p169_T1{p169_G50.F0, p169_G50.F1}), (id[uint](uint(';')) % (id[uint](uint(0)) | 1)), (id[int](int(1)) - int(-7882660384457408937)), int(1<<(id[uint](uint(0o3))&63))})
}
v69 := f52(p169_G50.F1)
_ = v69
_ = v69
out("169.41", v69)
a70 := [2]int{+v69.F3, v69.F3}
_ = a70
a71, p72 := a70, &a70
_, _ = a71, p72
for i, x := range a70 {
a70[(i+1)%2] = x
}
out("169.42", a70, a71, a70 == a71, *p72 == a70)
for i, x := range p72 {
p72[(i+1)%2] = x
}
out("169.43", a70, len(p72))
func(x [2]int) { x[0] = v69.F3; out("169.44", x) }(a70)
out("169.45", a70)
g73 := [2][2]int{a71, *p72}
_ = g73
g73[1][0], g73[0] = g73[0][1], g73[1]
out("169.46", g73)
out("169.47", a70, v69, p169_G50)
out("169.48", min(float64(id[float32](float32(1e10))), float64(1.0000001), float64(id[float64](float64(0)) + float64(0.5))), max(float64(id[float32](float32(1e10))), float64(1.0000001), float64(id[float64](float64(0)) + float64(0.5))))
z74 := complex(float64(0), float64(3))
_ = z74
z74 = z74*z74 + 5 - 3i
out("169.49", z74, real(z74), imag(z74), z74 == z74, -z74)
out("169.50", v69, p169_G50, a70)
}

// program 170
type p170_T1 struct {
	F0 [][3]uint8
	F1 [2]uint16
	F2 [2]int16
	F3 map[int][3]bool
}

type p170_T2 struct {
	F0 p170_T1
}

func p170_f3(a4 float32) [2]uint8 {
a4 += a4
a4 = a4
var v5 string
_ = v5
v5 += v5
v5 = string(cut(string(v5)))
a4 += float32(any(uint(uint(7608087703350794247))).(uint))
return ([2]uint8{})
}

func p170_f6() (r7 map[int]string) {
r7 = r7
v8 := string(string([]byte(string(rune(id[int32](int32(1)))))))
_ = v8
p9 := &v8
_ = p9
p10 := &p9
_ = p10
**p10 = "bc0\n"
out("170.1", v8, *p9)
*p10 = new(string)
out("170.2", p9 == &v8, *p9, *p9 == v8)
*p9, *p10 = v8, &v8
out("170.3", *p9, p9 == *p10)
return
}

var p170_G11 string = "\xff\n"

func p170_main() {
for v12, v13 := range "\u00e9\xc3" {
out("170.4", v12, v13)
try("170.6", func() {
x := []int{1, 2, 3}
_ = x
i := (int(len(p170_G11))) % 5
_ = i
out("170.5", x[i])
})
x15 := uint16(+(-id[uint16](uint16(2))))
_ = x15
out("170.7", x15, int8(x15), int(int8(x15)), uint(int(int8(x15))))
out("170.8", float32(x15), float64(x15), float32(float64(x15)))
x16 := float64(x15) / 3
_ = x16
out("170.9", x16, float32(x16), float64(x16), int64(int16(f2i(float64(x16)))), uint8(f2i(float64(x16))))
}
out("170.10", p170_G11)
x17 := int8(int8(f2i(float64(1.0000001))))
_ = x17
for _, n := range []int8{0, 1, 7, 8, 31, 32, 63, 64, 65} {
out("170.11", x17<<n, x17>>n, int8(1)<<n - 1, ^x17>>n)
}
var fs18 []func() int
for _, i19 := range []int{int(936424910074588418), int(id[int8](int8(3))), id[int](int(0)) & int(-9223372036854775808)} {
fs18 = append(fs18, func() int { i19 += 3; return i19 })
}
for n, f := range fs18 {
out("170.12", n, f(), f())
}
p170_G11 += p170_G11
p170_G11 = string(cut(string(p170_G11)))
out("170.13", p170_G11)
g20 := 0
_ = g20
L21:
g20++
{
var fs22 []func() int
for i23 := range seq("170.14", 3) {
fs22 = append(fs22, func() int { i23 += 6; return i23 })
}
for n, f := range fs22 {
out("170.15", n, f(), f())
}
x24 := int16((id[int16](int16(35)) << 15))
_ = x24
for _, n := range []uint64{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("170.16", x24<<n, x24>>n, int16(1)<<n - 1, ^x24>>n)
}
}
if g20 < 2 {
goto L21
}
out("170.17", p170_G11)
out("170.18", p170_G11)
}

// program 316
type p316_T1 int8

func p316_f2(a3 p316_T1, a4 float32) (r5 int64) {
a3, a3 = a3, a3
if max(id[uint8](uint8(0b11)), uint8(0)) != id[uint8](uint8(1)) ^ uint8(0) {
g6 := 0
_ = g6
L7:
g6++
{
var v8 bool = any(string(string(cut(fmt.Sprint(int64(-100)))))).(string) >= ""
_ = v8
}
if g6 < 1 {
goto L7
}
for v9, v10 := range string(cut(fmt.Sprint(any(int64(int64(2))).(int64)))) {
_, _ = v9, v10
var v12 bool = ((any(([1]int)(([1]int{int(9223372036854775807)})))) != (any(([2]uint32)(([2]uint32{uint32(0)})))) && a3 + a3 != p316_T1(id[int16](int16(1))))
_ = v12
for v13 := int(0); v13 < 1; v13++ {
a3, r5 = a3, int64(f2i(float64(0x1.8p1))) | r5
}
}
} else {
r5 = (r5 | (r5 * r5)) >> (func() uint8 { if false { return id[uint8](uint8(75)) << 0 }; return id[uint8](uint8(0)) * uint8(1) }() & 71)
}
a3 = a3 >> 0
return r5
}

func p316_f15(a16 p316_T1) (r17 p316_T1, r18 uint64) {
v19 := ([4][3]uint64{([3]uint64{r18, r18, r18})})
_ = v19
_ = v19
v19[uint(a16)%4], v19[0] = ([3]uint64{v19[uint(a16)%4][0], r18}), ([3]uint64{2: +r18})
var v20 []p316_T1 = ([]p316_T1{})
_ = v20
return a16 << (id[int](int(3)) & 63) % (^id[p316_T1](p316_T1(3)) | 1), (id[uint64](uint64(18446744073709551615)) << 63) / 9
}

var p316_G21 int = int(len(string(rune(id[int32](int32(0x0))))))

func p316_main() {
var v22 float64 = float64(float64((float64(id[uint8](uint8(0))) / float64(id[float64](float64(1e-3)) + float64(0.5)))) + float64(3))
_ = v22
g23 := 0
_ = g23
L24:
g23++
{
m25 := map[[2]uint8]uint8{[2]uint8{0, 2}: id[uint8](uint8(23)) << (id[int64](int64(9223372036854775807)) & 63), [2]uint8{1, 0}: uint8(3)}
_ = m25
delete(m25, [2]uint8{3, 1})
m25[[2]uint8{2, 0}] = +uint8(id[p316_T1](p316_T1(3)))
m25[[2]uint8{2, 0}] -= id[uint8](uint8(0b11111111)) &^ uint8(2)
m25[[2]uint8{0, 2}]++
out("316.1", len(m25))
n26 := 0
_ = n26
for k, v := range m25 {
_, _ = k, v
n26 += len(fmt.Sprint(k, v))
}
out("316.2", n26, len(m25))
clear(m25)
out("316.3", len(m25))
c27 := make(chan p316_T1, 2)
_ = c27
c27 <- id[p316_T1](p316_T1(-29)) / (id[p316_T1](p316_T1(-128)) | 1)
c27 <- p316_T1(0x0)
out("316.4", len(c27), <-c27, <-c27)
var d28 <-chan p316_T1 = c27
close(c27)
_, okd28 := <-d28
_, _ = 0, okd28
out("316.5", okd28)
}
if g23 < 4 {
goto L24
}
out("316.6", v22, p316_G21)
v22, p316_G21 = max(id[float64](float64(1e-3)), min(id[float64](float64(1e10)), v22)), p316_G21
c29, c30 := make(chan int, 1), make(chan string, 1)
_, _ = c29, c30
var n31 chan int
_ = n31
close(c29)
c30 <- "q"
L33:
for i32 := 0; ; i32++ {
select {
case <-c29:
c29 = nil
case x := <-c30:
_ = x
default:
break L33
}
if i32 > 5 { break }
}
out("316.7", len(c30))
s34 := []int32{id[int32](int32(2)) &^ int32(0o0), id[int32](int32(-2147483648)) << (id[int16](int16(0)) & 127), id[int32](int32(0x0)) << 31, id[int32](int32(1)) ^ int32(2147483647), tr("316.8", id[int32](int32(1)))}
_ = s34
s35 := s34[4:4:5]
_ = s35
out("316.9", s35, len(s35), cap(s35))
s34[1] = func() int32 { if true { return int32(2147483647) }; return int32(2147483647) }()
out("316.10", [0]int32(s34[:0]), *(*[0]int32)(s34))
out("316.11", copy(s34[2:], s34[4:]))
s35 = clip(append(clip(s35), s34...))
out("316.12", s34, s35, len(s35), cap(s35))
s36 := append([]int32(nil), s35...)
_ = s36
_ = s36
out("316.13", s34, v22, p316_G21)
}

// program 347
type p347_T1 struct {
	F0 string
	F1 [3]bool
	F2 [2]int
	F3 bool
}

type p347_T2 struct {
	F0 p347_T1
	F1 p347_T1
	F2 [4]uint8
}

type p347_T3 struct {
	F0 p347_T2
	F1 [1]float32
}

func p347_f4(a5 int64) int32 {
for v6 := int(0); v6 < 2; v6++ {
w8 := 0
_ = w8
for w8 < 3 {
w8++
g10 := 0
_ = g10
L11:
g10++
{
a5++
a5, a5 = a5, a5
v12 := string(string(cut(string(string(cut(string(string(cut(string(id[string]("axyz\n") + "\""))) + string(cut(string(id[string](" é\xe4\xb8") + "\x00\u00e9a")))))) + string(cut(fmt.Sprint("\xed\xa0\x80")))))))
_ = v12
_ = v12
}
if g10 < 4 {
goto L11
}
w13 := 0
_ = w13
for w13 < 1 {
w13++
v6 := (p347_T1{F0: string(cut(string(string([]rune(id[string](""))) + string(rune(id[int32](int32(0))))))), F3: (func() bool { if false { return false }; return false }() || any(bool(false)).(bool))})
_ = v6
_ = v6
}
w16 := 0
_ = w16
for w16 < 5 {
w16++
a5 -= a5 << (a5 % (id[int64](int64(-9223372036854775808)) | 1) & 127)
a5++
a5 >>= -id[uint8](uint8(255)) ^ ^id[uint8](uint8(1))
}
}
}
a5 = a5
a5--
return int32(id[uintptr](uintptr(2)) % 2)
}

func p347_f18(a19 int) (r20 uintptr, r21 map[bool]float64) {
var f22, g23 func(int) int
f22 = func(n int) int { if n <= 0 { return 3 }; return g23(n-1) + n }
g23 = func(n int) int { if n <= 0 { return 6 }; return f22(n-1) * 2 }
m24 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m24
out("347.1", f22(6), m24["sum"](1, 2, a19), m24["n"](), m24["n"]([]int{1, 2}...), m24["x"] == nil)
var v25 []int8 = ([]int8{})
_ = v25
return
}

var p347_G26 p347_T1 = (p347_T1{string(cut(string(id[string](" \U0001F600\x00\u00e9") + "\xc3"))), ([3]bool{0: false}), ([2]int{int(7194319950189846249)}), id[float32](float32(0.1)) <= float32(3)})

var p347_G27 p347_T3 = (p347_T3{F0: (p347_T2{(p347_T1{F3: true, F1: ([3]bool{true, true})}), (p347_T1{F3: false, F1: ([3]bool{false, true, false}), F2: ([2]int{int(0x7ffffffffffffffe)})}), ([4]uint8{uint8(1)})})})

type p347_I28 interface{ Area(int) int }

type p347_A29 struct{ w, h int }

func (a p347_A29) Area(k int) int { return a.w*a.h + k }

type p347_B30 struct{ r []int }

func (b *p347_B30) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p347_F31 func(int) int

func (f p347_F31) Area(k int) int { return f(k) * 2 }

type p347_N35 uint

type p347_S36 struct {
	A p347_N35
	b p347_T1
	C []p347_N35
	D map[string]p347_N35
	E any
	F *int
}

type p347_I37 struct{ x int }

func (i p347_I37) String() string { return fmt.Sprintf("<%d>", i.x) }

func p347_va46(k int, xs ...p347_T1) (int, bool, []p347_T1) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p347_main() {
x32 := []p347_I28{p347_A29{2, 2}, &p347_B30{}, (*p347_B30)(nil), p347_F31(func(k int) int { return k + 8 }), nil}
_ = x32
for i, x33 := range x32 {
switch y := x33.(type) {
case nil:
out("347.2", i, y == nil)
case p347_A29:
y.w++
out("347.3", i, y.w, y.Area(1), x33.Area(1), x33 == p347_I28(p347_A29{1, 2}))
case *p347_B30:
out("347.4", i, y == nil, x33 == nil, y.Area(2), x33.Area(3), x33 == x33)
default:
out("347.5", i, x33.Area(4))
}
}
try("347.6", func() { out("347.7", x32[3] == x32[2]) })
_, o34 := any(p347_A29{}).(p347_I28)
_, _ = 0, o34
out("347.8", o34)
v38 := p347_S36{p347_N35(uint(id[uint64](uint64(7533373003367369704)))), p347_G27.F0.F0, []p347_N35{1, 2}, map[string]p347_N35{"k": 3}, error(nil), nil}
_ = v38
fmt.Printf("%s %#v\n", "347.9", v38)
fmt.Printf("%s %v\n", "347.10", v38)
fmt.Printf("%s %T %T %T %T\n", "347.11", v38.A, v38.C, v38.D, v38.E)
fmt.Printf("%s %d\n", "347.12", v38.C)
try("347.15", func() {
for i := range seq("347.13", 3) {
for j := range seq("347.14", 3) {
if j == 1 { panic(fmt.Sprint(i, j)) }
}
}
})
out("347.16", p347_G26, p347_G27)
v39, v40 := p347_f18(any(int(p347_G26.F2[1] + p347_G26.F2[0])).(int))
_, _ = v39, v40
_, _ = v39, v40
out("347.17", v39)
out("347.18", v39, p347_G27, p347_G26)
m41 := map[float32]int{}
_ = m41
n42 := float32(math.NaN())
_ = n42
m41[n42] = 1
m41[n42] = 2
m41[0] = p347_G26.F2[0] % (p347_G26.F2[v39%2] | 1)
m41[float32(math.Copysign(0, -1))]++
delete(m41, n42)
n43 := 0
_ = n43
for k, v := range m41 {
if k != k {
n43 += v
}
}
_, o44 := m41[n42]
_, _ = 0, o44
out("347.19", len(m41), n43, o44, m41[0])
a45 := [2]float32{n42, 1}
_ = a45
out("347.20", a45 == a45, any(a45) == any(a45), min(n42, 1), max(1, n42))
try("347.22", func() {
x := string(cut(string(p347_G26.F0 + p347_G26.F0)))
_ = x
i := (+int(len(id[string]("\"\xe4\xb8")))) & 3
_ = i
out("347.21", x[i])
})
s47 := []p347_T1{(p347_T1{"a\n", p347_G26.F1, ([2]int{p347_G26.F2[0]}), false}), (p347_T1{F0: p347_G26.F0, F1: ([3]bool{true, p347_G26.F3, p347_G26.F1[0]}), F2: p347_G26.F2, F3: p347_G26.F3})}
_ = s47
a48, b49, c50 := p347_va46(1, s47...)
_, _, _ = a48, b49, c50
out("347.23", a48, b49, c50, s47)
a48, b49, _ = p347_va46(1)
out("347.24", a48, b49)
a48, b49, c50 = p347_va46(0, (p347_T1{F3: true, F1: p347_G26.F1, F2: p347_G26.F2}))
out("347.25", a48, b49, c50)
out(fmt.Sprint(p347_va46(1, nil...)))
out("347.26", v39, p347_G27, p347_G26)
out("347.27", p347_G27, v39, p347_G26)
}

// program 356
type p356_T1 struct {
	F0 float64
	F1 [2]int
}

func p356_f2() int8 {
{
if (!(((p356_T1{F1: ([2]int{int(2)})})) == ((p356_T1{float64(1e-3), ([2]int{int('&')})})))) {
goto L4
}
{
}
L4:
;
}
for v5 := uint8(0); v5 < 2; v5++ {
}
return int8(len(id[string]("")))
}

func p356_f7(a8 [4]float32, a9 any, a10 p356_T1) p356_T1 {
try("356.2", func() {
var x any = any(p356_T1(a10))
out("356.1", x.(bool))
})
a11 := byInt{{a10.F1[1], 0}, {a10.F1[1] / 3, 1}, {int(len(id[string](""))), 2}, {a10.F1[0], 3}}
_ = a11
sort.SliceStable(a11, func(i, j int) bool { return a11[i].k > a11[j].k })
out("356.3", a11)
out("356.4", sort.Search(1, func(i int) bool { return i*i >= 34 }))
return a10
}

func p356_f12(a13 p356_T1)  {
s14 := []p356_T1{(p356_T1{float64(-1e30), a13.F1}), a13, a13, (p356_T1{a13.F0, a13.F1})}
_ = s14
s15 := s14[3:3]
_ = s15
out("356.5", s15, len(s15), cap(s15))
s15 = clip(append(clip(s15), s14...))
s15 = clip(append(clip(s15), s14...))
out("356.6", s14, s15, len(s15), cap(s15))
s16 := append([]p356_T1(nil), s15...)
_ = s16
_ = s16
s17 := make([][]p356_T1, 2)
_ = s17
for i := range s17 {
s17[i] = append(s17[i], s14...)
s17[i][i] = (p356_T1{a13.F0, ([2]int{})})
}
out("356.7", s17)
a13.F1[1] = -int(id[int8](int8(2)) + int8('H'))
}

var p356_G18 string = "\n \"世"

func p356_va22(k int, xs ...float64) (int, bool, []float64) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p356_main() {
var w19 sync.WaitGroup
var mu21 sync.Mutex
x20 := map[int]int{}
_ = x20
for i := range 3 {
w19.Add(1)
go func() {
defer w19.Done()
mu21.Lock()
defer mu21.Unlock()
x20[i%3] += i
}()
}
w19.Wait()
out("356.8", x20)
s23 := []float64{float64(1), max(id[float64](float64(1e10)), float64(16777217))}
_ = s23
a24, b25, c26 := p356_va22(1, s23...)
_, _, _ = a24, b25, c26
out("356.9", a24, b25, c26, s23)
a24, b25, _ = p356_va22(1)
out("356.10", a24, b25)
a24, b25, c26 = p356_va22(0, float64(id[float64](float64(16777217)) / id[float64](float64(0))))
out("356.11", a24, b25, c26)
out(fmt.Sprint(p356_va22(1, nil...)))
a27, b28 := complex128(complex(3, 2)), complex(float64(0), 4)
_, _ = a27, b28
c29 := a27*b28
_ = c29
out("356.12", c29, a27+b28, a27-b28*2i, -a27, a27 == b28, real(c29), imag(c29) + 1, c29 / 2, a27 / (0+4i))
c29 -= a27
c29++
out("356.13", c29, any(c29) == any(a27), map[complex128]int{a27: 1}[a27])
out("356.14", p356_G18)
{
if (true && false && id[int](int(3)) >= int(0o1)) {
for v32 := int(0); v32 < 4; v32++ {
p356_f12((p356_T1{float64(id[float64](float64(-2.25)) * float64(0x1.8p1)), ([2]int{})}))
a34, b35 := complex64(complex(-8, 8)), complex(float32(6), -7)
_, _ = a34, b35
c36 := a34*b35
_ = c36
out("356.15", c36, a34+b35, a34-b35*2i, -a34, a34 == b35, real(c36), imag(c36) + 1, c36 / 2, a34 / (0+4i))
c36 -= a34
c36++
out("356.16", c36, any(c36) == any(a34), map[complex64]int{a34: 1}[a34])
try("356.18", func() {
x := int64(len(p356_G18))
_ = x
defer func() { out("356.17", x) }()
y := (id[int64](int64(9223372036854775806)) | int64(2)) &^ (id[int64](int64(30)) &^ int64(-9223372036854775808)) & 1
_ = y
x %= y
})
}
goto L31
}
{
v37 := uint(uint(0xfffffffffffffffe))
_ = v37
_ = v37
m38 := map[int]int32{12: id[int32](int32(2)) << (id[uint32](uint32(1)) & 71), 11: id[int32](int32(-1134168263)) << 7}
_ = m38
m38[18] = func() int32 { if (((p356_T1{F0: float64(1e-3), F1: ([2]int{int(9223372036854775806)})})) != ((p356_T1{F1: ([2]int{0: int(3)}), F0: float64(-1e30)}))) { return id[int32](int32(-58)) / 2 }; return int32(id[int](int(0))) }()
delete(m38, 12)
out("356.19", len(m38))
out("356.20", m38)
n39 := 0
_ = n39
for k, v := range m38 {
_, _ = k, v
n39 += len(fmt.Sprint(k, v))
delete(m38, k)
}
out("356.21", n39, len(m38))
}
L31:
out("356.22")
}
type T40 struct {
A int8
B [3]int16
C struct{ D, E int8 }
}
l41 := T40{A: any(int8(int8(74))).(int8), B: ([3]int16{int16(2)})}
_ = l41
l42 := l41
_ = l42
l42.C.D, l42.C.E = 5, l42.C.D
out("356.23", l41 == l42, l41, l42, fmt.Sprintf("%T %+v", l41, l42))
l41n := struct{ A int8; B [][3]int16 }{int8(44), [][3]int16{([3]int16{})}}
_ = l41n
out("356.24", l41n)
l42p := [...]*T40{&l41, {}, nil}
_ = l42p
l42p[0].C.E = 9
out("356.25", l41.C, *l42p[1] == T40{}, l42p[2] == nil)
l42m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l42m
out("356.26", l42m)
a43, b44 := complex128(complex(7, -4)), complex(float64(4), -8)
_, _ = a43, b44
c45 := a43*b44
_ = c45
out("356.27", c45, a43+b44, a43-b44*2i, -a43, a43 == b44, real(c45), imag(c45) + 1, c45 / 2, a43 / (0+4i))
c45 += a43
c45++
out("356.28", c45, any(c45) == any(a43), map[complex128]int{a43: 1}[a43])
out("356.29", p356_G18)
out("356.30", p356_G18)
}

// program 369
type p369_T1 uint64

func p369_f2(a3 float32, a4 [2]uint8) p369_T1 {
if v5 := float32(a3); v5 == v5 && (string(cut(fmt.Sprint("a0\xc3"))) != "\x00\"\xff世") {
var v6 int = int((id[int16](int16(1)) + int16(0b111111111111110)) >> (id[int32](int32(-79)) << (id[uint32](uint32(0)) & 71) & 63))
_ = v6
} else {
if (p369_T1(a4[1]) <= id[p369_T1](p369_T1(0)) | p369_T1(18446744073709551614)) {
return id[p369_T1](p369_T1(0)) << (id[int32](int32(3)) & 63) & (id[p369_T1](p369_T1(2)) << 8)
}
for v7, v8 := range a4 {
_, _ = v7, v8
if ((any(([4]string)(([4]string{"\xed\xa0\x80"})))) != (any(p369_T1(p369_T1(17))))) {
a4[uint(v7)%2] = uint8(254)
v5 = v5
}
}
a3 *= float32(float32(v5) - any(float32(float32(-7.75))).(float32))
}
return p369_T1(id[uint](uint(0)) % (id[uint](uint(1)) | 1))
}

func p369_f10(a11 string) int8 {
if (!func() bool { if true { return true }; return true }()) {
if id[p369_T1](p369_T1(2)) | p369_T1(0) >= p369_T1(0) {
a11 = a11
a11 = string(rune(+id[int32](int32(0))))
} else {
if ((([3]bool{true})) == (([3]bool{false}))) {
a11 = a11
a11 = a11
}
}
a11 += a11
a11 = string(cut(string(a11)))
}
a11 = a11
if (id[uint8](uint8(25)) * uint8(254)) >= -id[uint8](uint8('M')) {
if !(id[uint](uint(18446744073709551615)) <= uint(2166122521736588799)) {
w12 := 0
_ = w12
for {
w12++
if w12 > 5 {
break
}
a11 = a11
}
} else {
}
} else {
var v14 uint32 = uint32(id[uint8](uint8(0)) << (id[int64](int64(1)) & 7) * [...]uint8{uint8(255), uint8(20), uint8(3)}[1])
_ = v14
if (int64(1<<(id[uint](uint(0))&63)) < func() int64 { if true { return int64(9223372036854775807) }; return int64(-30) }()) {
a11 = string(cut(fmt.Sprint(func() float64 { if [...]bool{true, false, true}[v14%3] { return float64(id[float64](float64(0x1.8p1)) * float64(0x1.8p1)) }; return float64(id[float64](float64(1e-3)) / id[float64](float64(1.0000001))) }())))
} else {
switch {
case p369_T1(id[uint16](uint16(0x61b5))) >= p369_T1(1):
case id[bool](false):
a11 += string(cut(string(id[string]("a") + "")))
a11 = string(cut(string(a11)))
v14 = v14
default:
v14 = +id[uint32](uint32(1)) & (v14 * v14) + v14
a11 = "\t\""
}
v14 %= func() uint32 { if true { return v14 }; return uint32(4294967295) }() | func() uint32 { if true { return v14 }; return uint32(4294967294) }() | 1
v14 &^= uint32(id[int](int(1)))
}
v14 = uint32(id[uint8](uint8(0)) & uint8(206))
}
return ^id[int8](int8(1)) % 10
}

type p369_I17 interface{ Area(int) int }

type p369_A18 struct{ w, h int }

func (a p369_A18) Area(k int) int { return a.w*a.h + k }

type p369_B19 struct{ r []int }

func (b *p369_B19) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p369_F20 func(int) int

func (f p369_F20) Area(k int) int { return f(k) * 2 }

type p369_M24 int

func (m p369_M24) Val(x int) p369_M24 { return p369_M24(int(f2i(float64(id[uintptr](uintptr(3)))))) }

func (m *p369_M24) Inc() *p369_M24 {
	*m += 3
	return m
}

func (m *p369_M24) Do(x int) { v := *m; { m := v; _ = m; *(&v) = p369_M24(int(m)) }; *m = v }

func (m p369_M24) String() string { return fmt.Sprintf("<%d>", int(m)) }

func p369_f15(a16 int64) int16 {
a16 = a16
if (any(p369_T1(p369_T1(0)))) != (any(p369_T1(p369_T1(1)))) && id[int16](int16(32767)) <= int16(0) {
x21 := []p369_I17{p369_A18{5, 3}, &p369_B19{}, (*p369_B19)(nil), p369_F20(func(k int) int { return k + 7 }), nil}
_ = x21
for i, x22 := range x21 {
switch y := x22.(type) {
case nil:
out("369.1", i, y == nil)
case p369_A18:
y.w++
out("369.2", i, y.w, y.Area(1), x22.Area(1), x22 == p369_I17(p369_A18{1, 2}))
case *p369_B19:
out("369.3", i, y == nil, x22 == nil, y.Area(2), x22.Area(3), x22 == x22)
default:
out("369.4", i, x22.Area(4))
}
}
try("369.5", func() { out("369.6", x21[3] == x21[4]) })
_, o23 := any(p369_B19{}).(p369_I17)
_, _ = 0, o23
out("369.7", o23)
}
m25 := p369_M24(int(f2i(float64(0.5))))
_ = m25
g26, h27 := m25.Val, m25.Inc
_, _ = g26, h27
var i28 any = m25
m25.Inc().Inc()
h27()
m25.Do(id[int](int(1)) + int(0))
out("369.8", m25, g26(2), i28, i28 == any(m25), i28.(p369_M24).Val(1))
out("369.9", (*p369_M24).Inc(&m25) == &m25)
out("369.10", m25)
for _, f := range []func(int) p369_M24{m25.Val, m25.Val} {
m25++
out("369.11", f(1))
}
{
defer func(f func(int) p369_M24) { out("369.12", f(1)) }(m25.Val)
m25--
}
return int16(32767) ^ -id[int16](int16(2))
}

type p369_N39 uint16

type p369_S40 struct {
	A p369_N39
	b uint16
	C []p369_N39
	D map[string]p369_N39
	E any
	F *int
}

type p369_I41 struct{ x int }

func (i p369_I41) String() string { return fmt.Sprintf("<%d>", i.x) }

type p369_P43[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p369_P43[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p369_P43[K, V]) Swap(f func(V) K, g func(K) V) p369_P43[K, V] { return p369_P43[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p369_P43[_, V]) Val() V { return p.v }

type p369_L44[T any] struct {
	next *p369_L44[T]
	val  T
}

func (l *p369_L44[T]) Push(x T) *p369_L44[T] { return &p369_L44[T]{l, x} }

func (l *p369_L44[T]) All() func(func(int, T) bool) {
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

func p369_main() {
m30 := map[[2]uint8]string{[2]uint8{0, 0}: string(cut(string(id[string]("bcé") + ""))), [2]uint8{1, 5}: string(cut(string(id[string]("") + "xyz\xe4\xb8")))}
_ = m30
m30[[2]uint8{1, 5}] = func() string { if id[p369_T1](p369_T1(0)) <= p369_T1(3) { return string(cut(string((id[string]("\x00") + "a\u00e9\xe4\xb8\U0001F600")))) }; return string(func(s31 string, n uint) string { return s31[n%uint(len(s31)+1):] }("\u00e9\x00", id[uint](uint(0b11)))) }()
v32, v33 := m30[[2]uint8{3, 5}]
_, _ = v32, v33
out("369.13", v32, v33)
out("369.14", len(m30))
n34 := 0
_ = n34
for k, v := range m30 {
_, _ = k, v
n34 += len(fmt.Sprint(k, v))
}
out("369.15", n34, len(m30))
v35 := p369_T1(p369_T1(uint16(1<<(id[uint](uint(18446744073709551614))&63))) << (uint32(id[uint8](uint8(255))) + id[uint32](uint32(3)) & uint32(1)))
_ = v35
_ = v35
v32 = string(cut(string(string(cut(fmt.Sprint(!v33))) + v32)))
v36 := p369_T1(p369_T1(id[int16](int16(36))) + v35)
_ = v36
p37 := &v36
_ = p37
p38 := &p37
_ = p38
**p38 = v35 ^ p369_T1(2)
out("369.16", v36, *p37)
*p38 = new(p369_T1)
out("369.17", p37 == &v36, *p37, *p37 == v36)
*p37, *p38 = min(v36, v36, v36 &^ v36), &v36
out("369.18", *p37, p37 == *p38)
v42 := p369_S40{p369_N39(id[uint16](uint16(0))), uint16(65535), []p369_N39{1, 2}, map[string]p369_N39{"k": 3}, nil, nil}
_ = v42
fmt.Printf("%s %+v\n", "369.19", v42)
fmt.Printf("%s %#v\n", "369.20", v42)
fmt.Printf("%s %T %T %T %T\n", "369.21", v42.A, v42.C, v42.D, v42.E)
fmt.Printf("%s %d\n", "369.22", v42.C)
fmt.Printf("%s %+d\n", "369.23", v42.A)
fmt.Printf("%s %x\n", "369.24", "\t\xed\xa0\x80a\xff")
v35 = v35 / 18446744073709551615 | p369_T1(id[int32](int32(0))) ^ p369_T1(len(id[string]("é")))
v36 ^= p369_f2(float32(0.5), ([2]uint8{uint8(0b0)}))
out("369.25", v32, v33, v35)
var p45 p369_P43[p369_T1, p369_T1]
out("369.27", p45.Put(v35, v36), p45.Put(p369_T1(len(v32)), tr("369.26", v35)))
out("369.28", p45, p45.Val(), strings.Contains(fmt.Sprintf("%T", p45), "["))
out("369.29", p45.Swap(func(a p369_T1) p369_T1 { return min(v35, max(v36, v35)) }, func(a p369_T1) p369_T1 { return v36 }))
var l46 *p369_L44[p369_T1]
l46 = l46.Push(v35 + v36)
l46 = l46.Push(v36)
l46 = l46.Push(v35 + v35)
for v47, v48 := range l46.All() {
out("369.30", v47, v48)
if (v33) {
break
}
}
p45q := p369_P43[p369_T1, p369_P43[int, string]]{}
_ = p45q
p45q.v.Put(4, string(cut(string(v32 + v32))))
out("369.31", p45q.v.v, p45q.v.n, p45q)
v35 = (id[p369_T1](p369_T1(0)) / 10)
f52 := func() (r50 int8, e51 error) {
defer func() { if x := recover(); x != nil { e51 = fmt.Errorf("r %v", x) } }()
for v53 := range 3 {
defer func() { out("369.32", v53, r50) }()
}
if (v33) { panic(int8(r50)) }
return func() int8 { if !false { return id[int8](int8(0b11)) >> (id[uint8](uint8(254)) & 71) }; return int8(id[uint16](uint16(1))) }(), nil
}
v54, v55 := f52()
_, _ = v54, v55
out("369.33", v54, v55)
out("369.34", v36, v32, v33, v35)
}

// program 378
type p378_T1 struct {
	F0 bool
	F1 string
	F2 float32
	F3 [2]uint64
}

type p378_T2 float32

type p378_T3 struct {
	F0 bool
	F1 bool
	F2 int8
}

type p378_T4 struct {
	F0 [3]uint16
	F1 p378_T3
	F2 p378_T3
}

func p378_f5(a6 bool, a7 int) p378_T4 {
var v8 p378_T4 = (p378_T4{([3]uint16{uint16(0)}), (p378_T3{F2: int8(126), F1: true}), (p378_T3{a6, a6, int8(2)})})
_ = v8
v8.F1.F2 >>= id[uint8](uint8(3))
v8.F1.F2--
v8.F2.F2, v8.F2.F0 = +(v8.F2.F2 ^ v8.F2.F2), a6
return (p378_T4{([3]uint16{v8.F0[2], v8.F0[0], uint16(15)}), v8.F1, (p378_T3{v8.F1.F0, v8.F1.F0, v8.F1.F2})})
}

func p378_f9() (r10 map[int]p378_T3, r11 any) {
func() {
defer out("378.1")
defer func() { recover() }()
defer out("378.2", recover())
panic(id[int](int(0o777777777777777777777)) << (id[int64](int64(1)) & 7))
}()
return
}

var p378_G12 any = any(float64(float64(1e10)))

var p378_G13 p378_T1 = (p378_T1{F0: id[uintptr](uintptr(14402741760965290418)) < uintptr('^'), F2: float32((id[float32](float32(0)) + float32(1)))})

var p378_G14 map[[2]uint8]p378_T1 = (map[[2]uint8]p378_T1{[2]uint8{0, 4}: (p378_T1{true, "\"\t", float32(1.0000001), ([2]uint64{})}), [2]uint8{1, 1}: (p378_T1{F3: ([2]uint64{})})})

func p378_main() {
p378_G13.F1, p378_G13.F3 = string(cut(string(string(cut(string("\xed\xa0\x80\x00\xff" + p378_G13.F1))) + p378_G13.F1))), p378_G13.F3
type T15 struct {
A uint32
B bool
C struct{ D, E int8 }
}
l16 := T15{A: id[uint32](uint32(1)) / 10, B: tr("378.3", p378_G13.F0)}
_ = l16
l17 := l16
_ = l17
l17.C.D, l17.C.E = 5, l17.C.D
out("378.4", l16 == l17, l16, l17, fmt.Sprintf("%T %+v", l16, l17))
l16n := struct{ A uint32; B []bool }{uint32(0), []bool{p378_G13.F0}}
_ = l16n
out("378.5", l16n)
l17p := [...]*T15{&l16, {}, nil}
_ = l17p
l17p[0].C.E = 9
out("378.6", l16.C, *l17p[1] == T15{}, l17p[2] == nil)
l17m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l17m
out("378.7", l17m)
x18 := -int16(len(p378_G13.F1))
_ = x18
switch y19 := x18 & 7; {
case y19 < 2, y19 == 5:
out("378.8", "a", y19)
case y19 == 3:
y19 := "in"
_ = y19
out("378.9", y19)
fallthrough
default:
out("378.10", "d", y19)
}
if y19 := x18 % 3; y19 == 0 {
out("378.11", y19)
} else if y19b := y19 + 1; y19b > 1 {
out("378.12", y19, y19b)
} else {
out("378.13", y19b, y19)
}
switch y19, k := x18, any(x18); v := k.(type) {
case string, nil:
out("378.14", v, y19)
case int16:
out("378.15", v+1 == y19+1)
}
switch x20 := any(p378_T4(p378_f5(p378_G13.F0, int(9223372036854775807)))).(type) {
case p378_T4:
_ = x20
out("378.16", x20)
case nil:
out("378.17", x20)
default:
out("378.18", fmt.Sprintf("%T", x20))
}
out("378.19", p378_G13, p378_G12)
func() {
defer func() { out("378.20", recover()) }()
defer func() { func() { out("378.21", recover()) }() }()
panic(any(int(int(-9223372036854775808))).(int))
}()
out("378.22", p378_G13, p378_G12)
out("378.23", p378_G13, p378_G12)
}

// program 404
type p404_T1 struct {
	F0 int16
	F1 [1]uintptr
}

type p404_T2 struct {
	F0 [3]int
}

type p404_T3 struct {
	F0 [2]int32
}

type p404_T4 uint16

func p404_f5(a6 [4]string, a7 p404_T4, a8 [3]uint16) (r9 [4]string) {
switch _ = (id[int](int(1)) << id[uint64](uint64(3))); (((id[uint32](uint32(1)) ^ uint32(86)) & 3)) {
case 2:
case 1:
switch ((func() int { if ((p404_T3{F0: ([2]int32{})})) == ((p404_T3{})) { return id[int](int(9223372036854775807)) << 15 }; return id[int](int(1)) + int(1) }() & 3)) {
case 1:
a6[a7%4] = r9[0]
switch {
case id[bool](false):
a8[2] |= max(a8[a7%3] ^ uint16(62285), a8[1] << (id[int](int(-9223372036854775808)) & 127))
v10 := (p404_T2{([3]int{int(9223372036854775806), ^id[int](int(1))})})
_ = v10
_ = v10
case min(id[float32](float32(-1e30)), float32(16777217)) <= float32(id[uint](uint(0))):
a8[0]--
a7++
case any(int32(int32(-1865974713))).(int32) < id[int32](int32(0x1)) ^ int32(2147483646):
if (string(rune(id[int32](int32(3)))) <= string(cut(string(a6[a7%4] + a6[a7%4])))) {
return r9
}
v11 := int8((min(id[int8](int8(70)), int8(2)) - (id[int8](int8(59)) << (id[uint32](uint32(0)) & 71))) &^ (id[int8](int8(0)) << 15 / (id[int8](int8(126)) + int8(6) | 1)))
_ = v11
_ = v11
case id[bool](true):
var v12 uint32 = uint32(0)
_ = v12
fallthrough
default:
r9[0] += "\xff\xff\xff\x00"
r9[0] = string(cut(string(r9[0])))
r9[a7%4] = a6[a7%4]
}
fallthrough
case 3:
case 2:
for _, v14 := range a6 {
_ = v14
if (min(id[int](int(0)), int(1), -id[int](int(-9223372036854775808))) <= int(len(v14))) {
continue
}
}
case 0:
}
default:
for v16 := int(0); v16 < 5; v16++ {
a8 = a8
a6[a7%4] += string(cut(string(a6[0] + "世\xff\xe4\xb8\xff")))
a6[a7%4] = string(cut(string(a6[a7%4])))
switch {
case (any(p404_T3((p404_T3{([2]int32{int32(0o17777777776), int32(0b1111111111111111111111111111110)})})))) == (any(int16(int16(-27751)))):
case func() bool { if (any(([4]string)(r9))) != (any(([2]uint16)(([2]uint16{1: a8[uint(v16)%3]})))) { return ((([4]float64{2: float64(-7.75)})) == (([4]float64{float64(16777217), float64(-2.25)}))) }; return ((p404_T1{F1: ([1]uintptr{uintptr(0x36)}), F0: int16(-73)})) != ((p404_T1{int16(-32768), ([1]uintptr{})})) }():
v18 := true
_ = v18
_ = v18
if (func() bool { if id[uint32](uint32(85)) != uint32(0) { return id[float64](float64(0.1)) > float64(-2.25) }; return any(bool(v18)).(bool) }()) {
continue
}
case uint8(a8[1]) != id[uint8](uint8(0)) & uint8(254):
v16 := int((v16 + v16 | func() int { if false { return v16 }; return int(0) }()) >> 15)
_ = v16
_ = v16
default:
if ((((p404_T1{})) != ((p404_T1{int16(32767), ([1]uintptr{uintptr(0o1)})})))) {
return ([4]string{string(cut(fmt.Sprint(int64(-8785721869962698817)))), r9[uint(v16)%4], string([]byte(r9[a7%4])), string(cut(fmt.Sprint(uint(0))))})
}
}
}
}
a7 = p404_T4(id[uint64](uint64(3))) >> 200 & a7
return ([4]string{r9[2], string(cut(string(a6[a7%4] + "\n")))})
}

func p404_f20() [4]uint64 {
try("404.2", func() {
n := (max(^id[int](int(1)), (id[int](int(0o2)) & int(9223372036854775806)))) % 3
_ = n
out("404.1", len(make([]int, n)))
})
func() {
defer func() { out("404.3", recover()) }()
func() {
defer func() { x := recover(); out("404.4", x); panic(fmt.Sprint(x, "!")) }()
panic(-id[int](int(2)))
}()
}()
f21 := func(n int) func(a, b int) int { out("404.5", n); return func(a, b int) int { return n + a*b } }
_ = f21
out("404.10", f21(tr("404.6", 1))(tr("404.7", 0), f21(tr("404.8", 0))(1, tr("404.9", 2))))
return ([4]uint64{uint64(len(id[string]("")))})
}

type p404_M28 int64

func (m p404_M28) Val(x int64) p404_M28 { return p404_M28(int64(m) % 2) }

func (m *p404_M28) Inc() *p404_M28 {
	*m += 3
	return m
}

func (m *p404_M28) Do(x int64) { v := *m; { m := v; _ = m; *(&v) = p404_M28(int64(id[int32](int32(2)) * int32(-96))) }; *m = v }

func (m p404_M28) String() string { return fmt.Sprintf("<%d>", int64(m)) }

func p404_f22(a23 p404_T2, a24 p404_T3, a25 p404_T4) (r26 []p404_T1, r27 []int32) {
m29 := p404_M28(int64(len(id[string]("\t\xc3"))))
_ = m29
g30, h31 := m29.Val, m29.Inc
_, _ = g30, h31
var i32 any = m29
m29.Inc().Inc()
h31()
m29.Do(int64(id[int8](int8(127))))
out("404.11", m29, g30(2), i32, i32 == any(m29), i32.(p404_M28).Val(1))
out("404.12", (*p404_M28).Inc(&m29) == &m29)
out("404.13", m29)
for _, f := range []func(int64) p404_M28{m29.Val, m29.Val} {
m29++
out("404.14", f(1))
}
{
defer func(f func(int64) p404_M28) { out("404.15", f(1)) }(m29.Val)
m29--
}
a34 := [3]string{tr("404.16", id[string]("")), string([]byte(id[string]("\xff"))), string(cut(string(id[string]("\x00") + "\U0001F600\n\"")))}
_ = a34
a35, p36 := a34, &a34
_, _ = a35, p36
for i, x := range a34 {
a34[(i+1)%3] = x
}
out("404.17", a34, a35, a34 == a35, *p36 == a34)
for i, x := range p36 {
p36[(i+1)%3] = x
}
out("404.18", a34, len(p36))
func(x [3]string) { x[0] = " "; out("404.19", x) }(a34)
out("404.20", a34)
g37 := [2][3]string{a35, *p36}
_ = g37
g37[1][1], g37[0] = g37[0][1], g37[1]
out("404.21", g37)
return
}

var p404_G38 map[int16]bool = (map[int16]bool{0: id[uint64](uint64(7)) <= uint64(2), 58: id[uint32](uint32(3)) == uint32(3)})

type p404_S39 struct {
	X int64
	Y [2]int8
}

type p404_S47 struct {
	X int32
	Y [2]int8
}

func p404_va59(k int, xs ...[1]float64) (int, bool, [][1]float64) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p404_main() {
m40 := map[p404_S39][]int{}
_ = m40
m41 := map[string]p404_S39{"a": {int64(id[uint8](uint8(254))), [2]int8{1, 2}}}
_ = m41
m42 := map[any]map[int]int64{}
_ = m42
for i43 := range 4 {
m40[p404_S39{int64(i43 % 2), [2]int8{int8(i43), 1}}] = append(m40[p404_S39{int64(i43 % 2), [2]int8{int8(i43), 1}}], i43)
}
out("404.22", len(m40), m40[p404_S39{0, [2]int8{0, 1}}], m40[p404_S39{}] == nil, m41["a"].Y[0], m41["b"].X, len(m41["b"].Y))
m42["s"] = map[int]int64{1: 2}
m42["s"][1] += 3
m42["s"][2]--
out("404.23", m42["s"], m42["s"][1], len(m42))
c44 := map[int]bool{}
_ = c44
for k45 := range 9 { c44[k45] = k45%3 == 0 }
for k45, v := range c44 { if v { delete(c44, k45) } }
out("404.24", len(c44), c44)
if v46 := int32(id[int32](int32(0)) + int32(-2147483648) + int32(id[uint16](uint16(3)))); v46 == v46 && (false) {
m48 := map[p404_S47][]int{}
_ = m48
m49 := map[string]p404_S47{"a": {any(int32(v46)).(int32), [2]int8{1, 2}}}
_ = m49
m50 := map[any]map[int]int32{}
_ = m50
for i51 := range 5 {
m48[p404_S47{int32(i51 % 2), [2]int8{int8(i51), 1}}] = append(m48[p404_S47{int32(i51 % 2), [2]int8{int8(i51), 1}}], i51)
}
out("404.25", len(m48), m48[p404_S47{0, [2]int8{0, 1}}], m48[p404_S47{}] == nil, m49["a"].Y[uint(v46)%2], m49["b"].X, len(m49["b"].Y))
m50["s"] = map[int]int32{1: 2}
m50["s"][1] += 3
m50["s"][2]--
out("404.26", m50["s"], m50['a'][1], len(m50))
c52 := map[int]bool{}
_ = c52
for k53 := range 9 { c52[k53] = k53%3 == 0 }
for k53, v := range c52 { if v { delete(c52, k53) } }
out("404.27", len(c52), c52)
p404_G38 = p404_G38
try("404.29", func() {
m := map[any]int{1: 2}
_ = m
k := any(1)
_ = k
out("404.28", m[k])
})
} else if (!true) {
s54 := string([]byte(string(cut(fmt.Sprint(false)))))
_ = s54
b55 := []byte(s54)
_ = b55
for i := range b55 { b55[i] ^= 48 }
out("404.30", s54, string(b55), len([]rune(string(b55))), []rune(s54), string(b55) < s54)
for i, c := range string(b55) {
out("404.31", i, c, string(c), string(b55)[i])
}
b55 = append(b55, s54...)
out("404.32", b55, copy(b55, "zz"), string(b55[:min(len(b55), 3)]))
}
w57 := make(chan int, 6)
_ = w57
x58 := make(chan [2]int)
_ = x58
for range 3 { go func() { s, k := 0, 0; for v := range w57 { s += v; k++ }; x58 <- [2]int{s, k} }() }
for i := range 18 { w57 <- i }
close(w57)
x58r := [3][2]int{<-x58, <-x58, <-x58}
_ = x58r
out("404.33", x58r[0][0]+x58r[1][0]+x58r[2][0], x58r[0][1]+x58r[1][1]+x58r[2][1])
out("404.34", p404_G38)
s60 := [][1]float64{([1]float64{float64(0.1)}), ([1]float64{float64(16777217)})}
_ = s60
a61, b62, c63 := p404_va59(1, s60...)
_, _, _ = a61, b62, c63
out("404.35", a61, b62, c63, s60)
a61, b62, _ = p404_va59(1)
out("404.36", a61, b62)
a61, b62, c63 = p404_va59(0, ([1]float64{}))
out("404.37", a61, b62, c63)
out(fmt.Sprint(p404_va59(1, nil...)))
out("404.38", p404_G38)
func() {
defer func() { out("404.39", recover()) }()
defer recover()
defer panic(id[int](int(-9223372036854775808)) | int(9223372036854775807))
}()
f66 := func() (r64 int, e65 error) {
defer func() { r64 = r64 }()
return r64, nil
}
v67, v68 := f66()
_, _ = v67, v68
out("404.40", v67, v68)
out("404.41", p404_G38)
}

// program 421
type p421_T1 struct {
	F0 bool
	F1 int
	F2 [1]int8
}

type p421_T2 uint32

func p421_f3(a4 uint32) uint {
a4 >>= uint8(uint8(id[uintptr](uintptr(0))))
var v6 string = string(func(s5 string, n uint) string { return s5[n%uint(len(s5)+1):] }("xyz", func() uint { if true || true { return id[uint](uint(1)) - uint(7261080328280628609) }; return id[uint](uint(0x0)) % 100 }()))
_ = v6
return func() uint { if false { return uint(14150318209305360449) }; return uint(0) }() ^ (id[uint](uint(74)) | uint(3))
}

type p421_B12 []byte

func (b *p421_B12) Write(p []byte) (int, error) {
	*b = append(*b, p...)
	return len(p), nil
}

func p421_f7(a8 int32, a9 [][3]int) (r10 p421_T1, r11 int16) {
a13 := id("bc\xc3\t")
_ = a13
b14 := []byte(a13)
_ = b14
for i := range b14 { b14[i] ^= 0x20 }
out("421.1", a13, string(b14), len([]rune(a13)), string([]rune(a13)) == a13)
var c15 p421_B12
fmt.Fprintf(&c15, "%v,%q", -30, a13)
fmt.Fprint(&c15, "世\t\t\xed\xa0\x80")
out("421.2", string(c15), strings.ToUpper(string(c15[:2])))
out("421.3", strings.Map(func(r rune) rune { if r == 'a' || r > 0x7f { return -1 }; return r + 1 }, a13), strings.FieldsFunc("", func(r rune) bool { return r == 'b' || r == ' ' }), strings.Compare(a13, " bc\t"))
g16 := 0
_ = g16
L17:
g16++
{
m18 := map[float64]int{}
_ = m18
n19 := float64(math.NaN())
_ = n19
m18[n19] = 1
m18[n19] = 2
m18[0] = r10.F1
m18[float64(math.Copysign(0, -1))]++
delete(m18, n19)
n20 := 0
_ = n20
for k, v := range m18 {
if k != k {
n20 += v
}
}
_, o21 := m18[n19]
_, _ = 0, o21
out("421.4", len(m18), n20, o21, m18[0])
a22 := [2]float64{n19, 1}
_ = a22
out("421.5", a22 == a22, any(a22) == any(a22), min(n19, 1), max(1, n19))
}
if g16 < 4 {
goto L17
}
return (p421_T1{(false && r10.F0), int(id[uint](uint(0xffffffffffffffff))), [...][1]int8{([1]int8{r10.F2[uint(a8)%1]}), r10.F2, r10.F2}[uint(r11)%3]}), int16(id[p421_T2](p421_T2(1))) + r11
}

type p421_N31 uint64

type p421_S32 struct {
	A p421_N31
	b uint
	C []p421_N31
	D map[string]p421_N31
	E any
	F *int
}

type p421_I33 struct{ x int }

func (i p421_I33) String() string { return fmt.Sprintf("<%d>", i.x) }

func p421_f23(a24 map[int8]int16, a25 p421_T2, a26 [1]float32) (bool, any) {
if v27 := int32(tr("421.6", id[int32](int32(0))) + int32(len(id[string]("")))); v27 == v27 && (id[uint16](uint16(45036)) > uint16(0o2517) && false) {
for v28, v29 := range a26 {
_, _ = v28, v29
v34 := p421_S32{p421_N31(id[uint64](uint64(0x2)) << (id[uint8](uint8(0)) & 71)), id[uint](uint(0b1001100010011001011000101000111111011101011000110111100111011110)) & uint(2), []p421_N31{1, 2}, map[string]p421_N31{"k": 3}, p421_N31(7), nil}
_ = v34
fmt.Printf("%s %#v\n", "421.7", v34)
fmt.Printf("%s %v\n", "421.8", v34)
fmt.Printf("%s %T %T %T %T\n", "421.9", v34.A, v34.C, v34.D, v34.E)
fmt.Printf("%s %08b\n", "421.10", v34.A)
v27 := float64(float64(uint(id[uintptr](uintptr(18446744073709551615)))))
_ = v27
_ = v27
s36 := string([]rune(string(cut(fmt.Sprint(v28)))))
_ = s36
b37 := []byte(s36)
_ = b37
for i := range b37 { b37[i] ^= 186 }
out("421.11", s36, string(b37), len([]rune(string(b37))), []rune(s36), string(b37) < s36)
for i, c := range string(b37) {
out("421.12", i, c, string(c), string(b37)[i])
}
b37 = append(b37, s36...)
out("421.13", b37, copy(b37, "zz"), string(b37[:min(len(b37), 3)]))
}
}
m39 := map[float64]int{}
_ = m39
n40 := float64(math.NaN())
_ = n40
m39[n40] = 1
m39[n40] = 2
m39[0] = [...]int{int(2), int(3)}[a25%2]
m39[float64(math.Copysign(0, -1))]++
delete(m39, n40)
n41 := 0
_ = n41
for k, v := range m39 {
if k != k {
n41 += v
}
}
_, o42 := m39[n40]
_, _ = 0, o42
out("421.14", len(m39), n41, o42, m39[0])
clear(m39)
out("421.15", len(m39))
a43 := [2]float64{n40, 1}
_ = a43
out("421.16", a43 == a43, any(a43) == any(a43), min(n40, 1), max(1, n40))
return false, any(p421_T1((p421_T1{false, int(-9223372036854775808), ([1]int8{int8(0o77)})})))
}

func p421_f44(a45 [3]float32) (r46 int8) {
for v47 := range int32(1) {
_ = v47
m49 := map[[2]uint8]string{[2]uint8{0, 3}: " \U0001F600\x00\t", [2]uint8{1, 2}: string(cut(string(id[string]("\U0001F600") + "\"")))}
_ = m49
v50, v51 := m49[[2]uint8{0, 3}]
_, _ = v50, v51
out("421.17", v50, v51)
delete(m49, [2]uint8{2, 2})
delete(m49, [2]uint8{3, 1})
out("421.18", len(m49))
n52 := 0
_ = n52
for k, v := range m49 {
_, _ = k, v
n52 += len(fmt.Sprint(k, v))
delete(m49, k)
}
out("421.19", n52, len(m49))
}
x53 := int8(int8(id[uintptr](uintptr(0))))
_ = x53
for _, n := range []uint64{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("421.20", x53<<n, x53>>n, int8(1)<<n - 1, ^x53>>n)
}
return
}

var p421_G54 []int = ([]int{})

var p421_G55 map[string][4]uint = (map[string][4]uint{"k1": ([4]uint{uint(0b100000111101001000010101111111011010100111000110001110001000100), uint(18446744073709551615)}), "zz": ([4]uint{3: uint(0b11)})})

var p421_G56 uint64 = (id[uint64](uint64(2)) - uint64(0)) & (id[uint64](uint64(2)) | uint64(0))

func p421_main() {
try("421.23", func() {
for i := range seq("421.21", 3) {
for j := range seq("421.22", 3) {
if j == 1 { panic(fmt.Sprint(i, j)) }
}
}
})
out("421.24", p421_G55, p421_G56, p421_G54)
var f57, g58 func(int) int
f57 = func(n int) int { if n <= 0 { return 9 }; return g58(n-1) + n }
g58 = func(n int) int { if n <= 0 { return 3 }; return f57(n-1) * 2 }
m59 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m59
out("421.25", f57(1), m59["sum"](1, 2, id[int](int(0x40)) >> (id[int16](int16(1)) & 7)), m59["n"](), m59["n"]([]int{1, 2}...), m59["x"] == nil)
out("421.26", p421_G54, p421_G56, p421_G55)
try("421.28", func() {
var x, y any = []int{1}, 1
out("421.27", x == y)
})
out("421.29", p421_G55, p421_G56, p421_G54)
for v60 := range 0 {
_ = v60
for v62 := int(0); v62 < 4; v62++ {
var fs64 []func() int
for i65 := range seq("421.30", 3) {
fs64 = append(fs64, func() int { i65 += 8; return i65 })
}
for n, f := range fs64 {
out("421.31", n, f(), f())
}
L68:
for v66 := range seq("421.32", 0) {
_ = v66
if ((([1]uint64{p421_G56})) != (([1]uint64{}))) {
continue
}
if (((id[int16](int16(2)) / 3) < id[int16](int16(3)) &^ int16(0o77777))) {
return
}
if (id[string]("\u00e9\xed\xa0\x80\txyz") != "\t\ta" || false) {
continue L68
}
}
}
}
out("421.33", p421_G55, p421_G56, p421_G54)
v69 := p421_f44(([3]float32{float32(id[float32](float32(1.0000001)) / id[float32](float32(16777217))), float32(id[float32](float32(3))), min(id[float32](float32(3)), float32(3))}))
_ = v69
_ = v69
out("421.34", v69)
out("421.35", p421_G54, p421_G55, v69)
out("421.36", p421_G55, v69, p421_G54, p421_G56)
}

// program 517
type p517_T1 struct {
	F0 string
	F1 uint64
	F2 [3]int64
	F3 string
}

func p517_f2(a3 int8) (r4 [3]uint32) {
var v5 bool = !(true && (true != false))
_ = v5
v6 := int(((id[int](int(-64)) * int(1) ^ id[int](int(-8939678227575146231)) / (-9223372036854775808)) << (func() int32 { if (any(([3]float64)(([3]float64{0: float64(0.1)})))) != (any(nil)) { return int32(2082369037) }; return int32(3) }() & 63)))
_ = v6
_ = v6
return
}

type p517_O12 struct {
	f  func(int) int
	gs [2]func() p517_O12
	n  int
}

func (o *p517_O12) Add(k int) int {
	o.n += k
	return o.n
}

func p517_f7(a8 [1]float32) (r9 uint, r10 []string) {
var v11 int = +(-id[int](int(2))) / 1
_ = v11
o13 := p517_O12{n: 8}
_ = o13
o13.f = o13.Add
o13.gs[1] = func() p517_O12 { o13.n *= 2; return o13 }
h14 := o13.gs[1]()
_ = h14
out("517.1", h14.n, h14.gs[0] == nil)
out("517.2", h14.f(0))
out("517.3", o13.n, h14.n)
m15 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m15
k16 := []string{"p", "q"}
_ = k16
k16f := m15["j"](k16...)
_ = k16f
out("517.4", k16f())
out("517.5", k16, m15["j"]("z")())
func(f func() int) { defer func() { out("517.6", f()) }(); out("517.7", f()) }(func() int { return o13.Add(1) })
return
}

var p517_G17 map[string]string = (map[string]string{"b": "bcbc", "ab": string([]byte(id[string]("\U0001F600xyz\xc3 ")))})

var p517_G18 map[bool]p517_T1 = (map[bool]p517_T1{})

type p517_E19 struct{ code int }

func (e *p517_E19) Error() string { return fmt.Sprint("e", e.code) }

type p517_E20 struct {
	w error
	n string
}

func (e p517_E20) Error() string { return e.n + ": " + e.w.Error() }

func (e p517_E20) Unwrap() error { return e.w }

type p517_O42 struct {
	f  func(int) int
	gs [2]func() p517_O42
	n  int
}

func (o *p517_O42) Add(k int) int {
	o.n += k
	return o.n
}

func p517_va55(k int, xs ...uint16) (int, bool, []uint16) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p517_main() {
e21 := error(&p517_E19{1})
_ = e21
e22 := error(p517_E20{e21, "w"})
_ = e22
e23 := fmt.Errorf("f %w", e21)
_ = e23
var e24 *p517_E19
var e25 p517_E20
out("517.8", errors.Is(e23, e21), errors.Is(e21, e23), e21 == e21, errors.Is(e23, &p517_E19{1}))
ok26 := errors.As(e23, &e24)
_ = ok26
ok27 := errors.As(e23, &e25)
_ = ok27
out("517.9", ok26, ok27, e24.code, e25.n, e23.Error(), errors.Unwrap(e22) == e21)
try("517.10", func() { panic(e22) })
try("517.11", func() { var e *p517_E19; var x error = e; out("517.12", x == nil, e == nil); _ = x.Error() })
for range func(yield func() bool) { for n30 := 0; n30 < 3 && yield(); n30++ { } } {
p517_G17 = p517_G17
}
out("517.13", p517_G17)
switch x32 := func() any { if id[int](int(0)) > int(3) { return tr("517.14", id[any](any(int(int(0))))) }; return tr("517.15", id[any](any(nil))) }().(type) {
case bool:
_ = x32
out("517.16", x32)
case [2]uint:
_ = x32
out("517.17", x32)
case nil:
out("517.18", x32)
default:
out("517.19", fmt.Sprintf("%T", x32))
}
L35:
for v33, v34 := range seq2[string](string(cut(string((id[string]("世a") + "\xc3\xe4\xb8")))), string(cut(string(id[string]("\nbc0\xff") + "世 \u00e9"))), string(cut(string(id[string]("\"é0é") + ""))), "0") {
_, _ = v33, v34
if (((any(([1]uint)(([1]uint{})))) == (any(nil)))) {
break L35
}
var f36, g37 func(int) int
f36 = func(n int) int { if n <= 0 { return 5 }; return g37(n-1) + n }
g37 = func(n int) int { if n <= 0 { return 7 }; return f36(n-1) * 2 }
m38 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m38
out("517.20", f36(5), m38["sum"](1, 2, (v33 ^ v33)), m38["n"](), m38["n"]([]int{1, 2}...), m38["x"] == nil)
}
x39 := uintptr(id[uintptr](uintptr(2)))
_ = x39
out("517.21", x39, uint(x39), int(uint(x39)), uint64(int(uint(x39))))
out("517.22", float32(x39), float64(x39), float32(float64(x39)))
x40 := float32(x39) / 3
_ = x40
out("517.23", x40, float32(x40), float64(x40), int64(int32(f2i(float64(x40)))), uint8(f2i(float64(x40))))
out("517.24", p517_G17)
try("517.26", func() {
x, y := int64(math.MinInt64), int64(-1)
_, _ = x, y
out("517.25", x / y, x % y, -x, x * y)
})
a41 := byInt{{id[int](int(9223372036854775806)) & int(2), 0}, {(id[int](int(9223372036854775807)) / 16), 1}, {max(id[int](int(0o777777777777777777776)), int(0x7fffffffffffffff)), 2}}
_ = a41
sort.Sort(sort.Reverse(a41))
out("517.27", a41)
out("517.28", sort.Search(26, func(i int) bool { return i*i >= 112 }))
out("517.29", p517_G17)
o43 := p517_O42{n: 6}
_ = o43
o43.f = o43.Add
o43.gs[1] = func() p517_O42 { o43.n *= 2; return o43 }
h44 := o43.gs[1]()
_ = h44
out("517.30", h44.n, h44.gs[0] == nil)
out("517.31", h44.f(9))
out("517.32", o43.n, h44.n)
m45 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m45
k46 := []string{"p", "q"}
_ = k46
k46f := m45["j"](k46...)
_ = k46f
out("517.33", k46f())
out("517.34", k46, m45["j"]("z")())
func(f func() int) { defer func() { out("517.35", f()) }(); out("517.36", f()) }(func() int { return o43.Add(1) })
out("517.37", p517_G17)
x47 := uintptr(uintptr(1<<((id[uint](uint(0)) + uint(15296832472647969146))&63)))
_ = x47
out("517.38", x47, uint32(x47), uint64(uint32(x47)), int32(uint64(uint32(x47))))
out("517.39", float32(x47), float64(x47), float32(float64(x47)))
x48 := float64(x47) / 3
_ = x48
out("517.40", x48, float32(x48), float64(x48), int64(int16(f2i(float64(x48)))), uint8(f2i(float64(x48))))
out("517.41", p517_G17)
a49 := []int8{[...]int8{int8(-82), int8(0o0)}[1], id[int8](int8(3)) / (id[int8](int8('4')) | 1), int8(id[uint16](uint16(65534))), (id[int8](int8(0b11010)) &^ int8(0b1111111))}
_ = a49
b50 := [3]int8{1, 2, 3}
_ = b50
for i, x := range a49 {
a49 = nil
out("517.42", i, x)
}
out("517.43", a49)
for i, x := range &b50 {
b50[2-i] += x
out("517.44", i, x)
}
out("517.45", b50)
var i51 struct { k int; v [2]int8 }
for i51.k, i51.v[i51.k%2] = range b50 {
if i51.k == 0 { break }
}
out("517.46", i51)
var f52, g53 func(int) int
f52 = func(n int) int { if n <= 0 { return 2 }; return g53(n-1) + n }
g53 = func(n int) int { if n <= 0 { return 7 }; return f52(n-1) * 2 }
m54 := map[string]func(...int) int{"sum": func(a ...int) (s int) { for _, x := range a { s += x }; return }, "n": func(a ...int) int { return len(a) }}
_ = m54
out("517.47", f52(0), m54["sum"](1, 2, (id[int](int(0b111111111111111111111111111111111111111111111111111111111111111)) & int(2))), m54["n"](), m54["n"]([]int{1, 2}...), m54["x"] == nil)
out("517.48", p517_G17)
s56 := []uint16{uint16(id[uint32](uint32(86))), (id[uint16](uint16(1)) * uint16(1))}
_ = s56
a57, b58, c59 := p517_va55(1, s56...)
_, _, _ = a57, b58, c59
out("517.49", a57, b58, c59, s56)
a57, b58, _ = p517_va55(1)
out("517.50", a57, b58)
a57, b58, c59 = p517_va55(0, uint16(id[uint](uint(12783809617404762901))))
out("517.51", a57, b58, c59)
out(fmt.Sprint(p517_va55(1, nil...)))
out("517.52", p517_G17)
}

// program 521
type p521_T1 uint16

func p521_f2(a3 p521_T1, a4 float64, a5 string) int {
a5, a5 = a5, a5
a5, a5 = a5, a5
g6 := 0
_ = g6
L7:
g6++
{
var v8 bool = !(id[uintptr](uintptr(3)) + uintptr(0b1111111111111111111111111111111111111111111111111111111111111110) != uintptr(2))
_ = v8
}
if g6 < 3 {
goto L7
}
return func() int { if id[uint64](uint64(18446744073709551615)) < uint64(0x1) { return max(id[int](int(0)), int(3)) }; return int(0) }()
}

func p521_f9(a10 p521_T1, a11 p521_T1, a12 uint8) (r13 p521_T1) {
for v14 := range 2 {
_ = v14
v14 = ((v14 + v14) >> (id[uint](uint(1)) >> (id[int16](int16(-21327)) & 63) & 71) * (v14 % 16 >> (id[int64](int64(-62)) & 63)))
}
var v16 float64
_ = v16
return
}

func p521_f17(a18 []int8, a19 p521_T1) []p521_T1 {
c20, c21 := make(chan int, 1), make(chan string, 1)
_, _ = c20, c21
var n22 chan int
_ = n22
select {
case n22 <- 1:
case x := <-c20:
out("521.1", x)
default:
out("521.2", "none")
}
for v23 := range seq("521.3", 2) {
_ = v23
v23 = ((int(0) + v23) * v23 % 3)
v26 := &a19
_ = v26
_ = v26
x27 := int64((id[int64](int64(0o3)) & int64(9223372036854775807)))
_ = x27
for _, n := range []int{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("521.4", x27<<n, x27>>n, int64(1)<<n - 1, ^x27>>n)
}
}
return func() []p521_T1 { if id[float32](float32(0x1.8p1)) != float32(16777217) { return ([]p521_T1{}) }; return ([]p521_T1{a19, a19, p521_T1(0)}) }()
}

var p521_G28 int16 = int16((id[uint8](uint8(254)) >> 0))

type p521_E29 struct{ code int }

func (e *p521_E29) Error() string { return fmt.Sprint("e", e.code) }

type p521_E30 struct {
	w error
	n string
}

func (e p521_E30) Error() string { return e.n + ": " + e.w.Error() }

func (e p521_E30) Unwrap() error { return e.w }

type p521_B47 []byte

func (b *p521_B47) Write(p []byte) (int, error) {
	*b = append(*b, p...)
	return len(p), nil
}

func p521_main() {
e31 := error(&p521_E29{7})
_ = e31
e32 := error(p521_E30{e31, "w"})
_ = e32
e33 := fmt.Errorf("f %w", e31)
_ = e33
var e34 *p521_E29
var e35 p521_E30
out("521.5", errors.Is(e33, e31), errors.Is(e31, e33), e31 == e31, errors.Is(e33, &p521_E29{1}))
ok36 := errors.As(e33, &e34)
_ = ok36
ok37 := errors.As(e33, &e35)
_ = ok37
out("521.6", ok36, ok37, e34.code, e35.n, e33.Error(), errors.Unwrap(e32) == e31)
try("521.7", func() { panic(e31) })
try("521.8", func() { var e *p521_E29; var x error = e; out("521.9", x == nil, e == nil); _ = x.Error() })
func() {
c := make(chan int)
_ = c
go func() {
defer close(c)
defer func() { out("521.10", recover()) }()
runtime.Goexit()
out("521.11")
}()
<-c
}()
v38 := p521_T1(p521_T1(id[uint8](uint8(0b0)) + uint8(3)) | ((id[p521_T1](p521_T1(65535)) / (id[p521_T1](p521_T1(0)) | 1)) + id[p521_T1](p521_T1('7')) * p521_T1(0x3)))
_ = v38
_ = v38
for v39, v40 := range seq2[bool](id[string]("世bc") != "bcé") {
_, _ = v39, v40
defer out("521.12", v39)
f44 := func() (r42 float64, e43 error) {
defer out("521.13", r42)
r42 = r42
return r42, nil
}
v45, v46 := f44()
_, _ = v45, v46
out("521.14", v45, v46)
a48 := id("世")
_ = a48
b49 := []byte(a48)
_ = b49
for i := range b49 { b49[i] ^= 0x20 }
out("521.15", a48, string(b49), len([]rune(a48)), string([]rune(a48)) == a48)
var c50 p521_B47
fmt.Fprintf(&c50, "%v,%q", 23, a48)
fmt.Fprint(&c50, "")
out("521.16", string(c50), strings.ToUpper(string(c50[:2])))
out("521.17", strings.Map(func(r rune) rune { if r == 'a' || r > 0x7f { return -1 }; return r + 1 }, a48), strings.FieldsFunc("0", func(r rune) bool { return r == 'b' || r == ' ' }), strings.Compare(a48, "0xyz"))
}
for v51, v52 := range string([]rune(string([]byte(id[string]("\U0001F600"))))) {
out("521.18", v51, v52)
m54 := map[[2]uint8]float32{[2]uint8{0, 4}: float32(id[float64](float64(1.0000001))), [2]uint8{1, 4}: tr("521.19", id[float32](float32(0.1)))}
_ = m54
v55, v56 := m54[[2]uint8{2, 1}]
_, _ = v55, v56
out("521.20", v55, v56)
delete(m54, [2]uint8{2, 1})
out("521.21", len(m54))
n57 := 0
_ = n57
for k, v := range m54 {
_, _ = k, v
n57 += len(fmt.Sprint(k, v))
}
out("521.22", n57, len(m54))
}
out("521.23", p521_G28, v38)
x58 := uint(id[uint](uint(0)) ^ uint(18446744073709551614) | func() uint { if false { return uint(0b11) }; return uint(2) }())
_ = x58
out("521.24", x58, int32(x58), int(int32(x58)), uint16(int(int32(x58))))
out("521.25", float32(x58), float64(x58), float32(float64(x58)))
x59 := float64(x58) / 3
_ = x59
out("521.26", x59, float32(x59), float64(x59), int64(int8(f2i(float64(x59)))), uint8(f2i(float64(x59))))
v60 := p521_f17(([]int8)(nil), any(p521_T1((v38 / (v38 | 1)))).(p521_T1))
_ = v60
_ = v60
out("521.27", v60)
if true {
p521_G28 = (p521_G28 &^ p521_G28 & p521_G28) & int16(uint32(1<<(id[uint](uint(0))&7)))
x61 := int(int(id[uintptr](uintptr(0))) & [...]int{int(0o1), int(9223372036854775807)}[uint(p521_G28)%2])
_ = x61
out("521.28", x61, uint8(x61), uint64(uint8(x61)), uint32(uint64(uint8(x61))))
out("521.29", float32(x61), float64(x61), float32(float64(x61)))
x62 := float64(x61) / 3
_ = x62
out("521.30", x62, float32(x62), float64(x62), int64(int32(f2i(float64(x62)))), uint8(f2i(float64(x62))))
}
out("521.31", p521_G28, v60, v38)
m63 := map[[2]uint8]int{[2]uint8{0, 4}: id[int](int(-8113265728365299059)) - int(9223372036854775806), [2]uint8{1, 0}: id[int](int(-76)) &^ int(1)}
_ = m63
delete(m63, [2]uint8{2, 0})
m63[[2]uint8{1, 0}] = tr("521.32", int(id[uint16](uint16(2))))
out("521.33", len(m63))
n64 := 0
_ = n64
for k, v := range m63 {
_, _ = k, v
n64 += len(fmt.Sprint(k, v))
}
out("521.34", n64, len(m63))
v65 := p521_f17(([]int8{int8(len(id[string]("0\U0001F600"))), id[int8](int8(1)) / (id[int8](int8(2)) | 1), id[int8](int8(127)) | int8(126)}), v38 ^ p521_T1(2) &^ v38)
_ = v65
_ = v65
out("521.35", v65)
out("521.36", v60, v65, v38)
out("521.37", v65, p521_G28, v38, v60)
}

// program 658
type p658_T1 float64

type p658_T2 struct {
	F0 p658_T1
	F1 [2]int
}

type p658_T3 struct {
	F0 map[bool][4]bool
	F1 p658_T2
}

type p658_T4 uint

func p658_f5(a6 p658_T1) (r7 int64) {
var v8 p658_T2 = (p658_T2{F1: ([2]int{})})
_ = v8
v9 := ([1]bool{(true || true) && (false || true)})
_ = v9
_ = v9
v8.F1[1] = +(v8.F1[uint(r7)%2] &^ v8.F1[1])
v8.F0 = p658_T1(min(max(a6, a6), p658_T1(v8.F0 * v8.F0)) / p658_T1(-a6 * p658_T1(v8.F0 - p658_T1(-2.25))))
r7 = int64(f2i(float64(max(id[float64](float64(1.0000001)), float64(3)) * float64(id[float64](float64(1))))))
return r7
}

type p658_A16 struct {
	X uint
	Y int
}

func (a p658_A16) Get(x uint) uint {
	return x
}

func (a *p658_A16) Set(x uint) {
	a.X, a.Y = [...]uint{a.X, a.X, a.X}[a.X%3] % (x + a.X | 1), a.Y
}

func (a p658_A16) Name() string { return fmt.Sprint("A", a.X) }

type p658_B17 struct {
	*p658_A16
	Z int
}

type p658_C18 struct {
	N string
	*p658_B17
	X int8
}

type p658_I19 interface {
	Get(uint) uint
	Name() string
}

func (b p658_B17) Name() string { return fmt.Sprint("B", b.Z, b.p658_A16.Name()) }

func p658_f10(a11 map[bool]string) int32 {
a12 := [3]uint64{min(id[uint64](uint64(1)), uint64(0b11)), uint64(len(id[string]("\xc3bc \""))), id[uint64](uint64(1)) & uint64(2)}
_ = a12
a13, p14 := a12, &a12
_, _ = a13, p14
for i, x := range a12 {
a12[(i+1)%3] = x
}
out("658.1", a12, a13, a12 == a13, *p14 == a12)
for i, x := range p14 {
p14[(i+1)%3] = x
}
out("658.2", a12, len(p14))
func(x [3]uint64) { x[0] = id[uint64](uint64(0b1)) % 16; out("658.3", x) }(a12)
out("658.4", a12)
g15 := [2][3]uint64{a13, *p14}
_ = g15
g15[1][2], g15[0] = g15[0][1], g15[1]
out("658.5", g15)
c20 := p658_C18{"n", &p658_B17{&p658_A16{^id[uint](uint(3)), id[int](int(0)) / 10}, 5}, 3}
_ = c20
g21 := c20.Get
_ = g21
h22 := c20.Set
_ = h22
c20.Set(+id[uint](uint(0o2)))
out("658.6", c20.p658_A16.X, c20.X, c20.Y, c20.Z, c20.Name())
out("658.7", g21(uint(id[uint32](uint32(2127423053)))))
h22(id[uint](uint(0)) & uint(18446744073709551615))
out("658.8", c20.p658_A16.X, c20.Get(1))
var i23 p658_I19 = &c20
g21i := i23.Get
_ = g21i
c20.Set(id[uint](uint(0)) / (id[uint](uint(2)) | 1))
out("658.9", i23.Name(), i23.Get(2), g21i(2))
d24 := c20
_ = d24
d24.Y = int(id[int32](int32(0x2)))
d24.Z++
out("658.10", c20.Y, d24.Y, c20.Z, d24.Z)
out("658.11", p658_A16.Get(p658_A16{+id[uint](uint(0)), id[int](int(66)) | int(1)}, 3), (*p658_A16).Name(c20.p658_A16), p658_C18.Name(c20))
return int32(id[p658_T4](p658_T4(0o261635377710015315400))) / (id[int32](int32(0o2)) >> id[uint16](uint16('a')) | 1)
}

type p658_S30 struct {
	G [2][2]uint32
	n string
}

func (s p658_S30) Mut(i int) p658_S30 {
	s.G[i%2][0]++
	s.n += "m"
	return s
}

func p658_f25(a26 any) string {
var v27 bool = ((true && true && true) != ([...]bool{false, true}[0] && id[uint8](uint8(22)) <= uint8(2)))
_ = v27
c28 := make(chan any)
_ = c28
go func() { defer func() { c28 <- recover() }(); var x []int; _ = x[4] }()
out("658.12", fmt.Sprint(<-c28))
a31 := p658_S30{G: [2][2]uint32{{1, 2}, {uint32(id[uint32](uint32(0))), 4}}}
_ = a31
b32 := a31
_ = b32
p34 := &b32.G[1]
_ = p34
p34[0]--
c33 := b32.Mut(1)
_ = c33
out("658.13", a31, b32, c33, a31 == b32, a31.G == c33.G, a31.G[0] == b32.G[0])
a31.G[0], a31.G[1] = a31.G[1], a31.G[0]
a31c := make(chan p658_S30, 1)
_ = a31c
a31c <- a31
a31.G[1][1] = 9
out("658.14", (<-a31c).G)
out("658.15", a31)
b32s := [...]p658_S30{{n: "x"}, 2: {n: "y"}}
_ = b32s
for _, e := range b32s { e.n += "z"; e.G[0][0] = 7 }
for i := range b32s { b32s[i].G[1][1] += uint32(i) }
out("658.16", b32s, len(b32s))
for v35 := range seq("658.17", 0) {
_ = v35
var v38 []int
_ = v38
var v39 float32
_ = v39
}
d40 := make(chan string, 4)
_ = d40
go func() {
defer close(d40)
defer func() { d40 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d40 <- "inner" }(); runtime.Goexit() }()
d40 <- "after"
}()
for x := range d40 { out("658.18", x) }
return string([]rune(any(string("")).(string)))
}

func p658_f41(a42 map[bool]p658_T4, a43 p658_T1) int64 {
a44 := [2]int8{int8(id[uint](uint(2))), id[int8](int8(2)) & int8(0x7e)}
_ = a44
a45, p46 := a44, &a44
_, _ = a45, p46
for i, x := range a44 {
a44[(i+1)%2] = x
}
out("658.19", a44, a45, a44 == a45, *p46 == a44)
for i, x := range p46 {
p46[(i+1)%2] = x
}
out("658.20", a44, len(p46))
func(x [2]int8) { x[0] = +id[int8](int8(0o177)); out("658.21", x) }(a44)
out("658.22", a44)
g47 := [2][2]int8{a45, *p46}
_ = g47
g47[1][1], g47[0] = g47[0][1], g47[1]
out("658.23", g47)
func() {
defer func() { out("658.24", recover()) }()
func() {
defer func() { x := recover(); out("658.25", x); panic(fmt.Sprint(x, "!")) }()
panic(id[int](int(9223372036854775807)) | int(-16))
}()
}()
try("658.27", func() {
n := int64(((id[int](int(2)) - int(-9223372036854775808)) >> any(uint64(uint64(3))).(uint64)) % 9)
_ = n
out("658.26", any(int(int(1))).(int) >> n)
})
return int64(9223372036854775807)
}

var p658_G48 p658_T1 = p658_T1(p658_T1(id[int8](int8(127))) * p658_T1(id[p658_T1](p658_T1(0)) - p658_T1(3)))

var p658_G49 p658_T2 = (p658_T2{})

var p658_G50 uint8 = uint8(2)

func p658_main() {
v51 := bool(false)
_ = v51
p52 := &v51
_ = p52
p53 := &p52
_ = p53
**p53 = v51
out("658.28", v51, *p52)
*p53 = new(bool)
out("658.29", p52 == &v51, *p52, *p52 == v51)
*p52, *p53 = id[uintptr](uintptr(3)) == uintptr(0b10), &v51
out("658.30", *p52, p52 == *p53)
p658_G50 %= ^p658_G50 | p658_G50 * p658_G50 | 1
p658_G50 = p658_G50
out("658.31", v51, p658_G50, p658_G49)
switch ((-(id[uintptr](uintptr(18446744073709551615)) | uintptr(3)) & 3)) {
case 2:
case 1, min(id[uintptr](uintptr(18446744073709551614)), uintptr(97)):
s54 := string(rune(id[int32](int32(0b1111111111111111111111111111111)) * int32(2147483647)))
_ = s54
b55 := []byte(s54)
_ = b55
for i := range b55 { b55[i] ^= 27 }
out("658.32", s54, string(b55), len([]rune(string(b55))), []rune(s54), string(b55) < s54)
for i, c := range string(b55) {
out("658.33", i, c, string(c), string(b55)[i])
}
b55 = append(b55, s54...)
out("658.34", b55, copy(b55, "zz"), string(b55[:min(len(b55), 3)]))
fallthrough
case 3:
p658_G49.F1[p658_G50%2] = int(f2i(float64(float64(id[float64](float64(0.5)) + float64(1)) + float64(id[int](int(9223372036854775807))))))
case 0:
out("658.36", min(id[uint32](uint32(1)) / 2, id[uint32](uint32(1)) >> 1, uint32(len(id[string](""))), tr("658.35", id[uint32](uint32(4)))), max(id[uint32](uint32(1)) / 2, id[uint32](uint32(1)) >> 1, uint32(len(id[string](""))), tr("658.35", id[uint32](uint32(4)))))
z57 := complex(float32(-1), float32(3))
_ = z57
z57 = z57*z57 + 3 - 3i
out("658.37", z57, real(z57), imag(z57), z57 == z57, -z57)
func() {
var f func()
defer func() { out("658.38", recover() != nil) }()
defer f()
out("658.39", f == nil)
}()
default:
m58 := map[float32]int{}
_ = m58
n59 := float32(math.NaN())
_ = n59
m58[n59] = 1
m58[n59] = 2
m58[0] = p658_G49.F1[0]
m58[float32(math.Copysign(0, -1))]++
delete(m58, n59)
n60 := 0
_ = n60
for k, v := range m58 {
if k != k {
n60 += v
}
}
_, o61 := m58[n59]
_, _ = 0, o61
out("658.40", len(m58), n60, o61, m58[0])
clear(m58)
out("658.41", len(m58))
a62 := [2]float32{n59, 1}
_ = a62
out("658.42", a62 == a62, any(a62) == any(a62), min(n59, 1), max(1, n59))
if (((v51 && true) && v51)) {
return
}
}
out("658.43", p658_G49, p658_G48, p658_G50)
p658_G50++
f65 := func() (r63 float32, e64 error) {
defer func() { r63 = float32(float32(float32(0.5) - r63) / r63) }()
return float32(int8(f2i(float64(-7.75)))), nil
}
v66, v67 := f65()
_, _ = v66, v67
out("658.44", v66, v67)
out("658.45", v51, p658_G48, p658_G50)
out("658.46", v51, p658_G49, p658_G50, p658_G48)
}

// program 874
type p874_T1 struct {
	F0 uint
	F1 uint64
	F2 [4]float64
	F3 int
}

func p874_f2(a3 p874_T1, a4 [2]uint16, a5 int16) (r6 int) {
for v7, v8 := range string(cut(string(string(cut(fmt.Sprint(int32(-605915582)))) + ""))) {
_, _ = v7, v8
if ((([2]int8{int8(127), int8(126)})) == (([2]int8{int8(1), int8(-51)}))) {
a5, a3.F1 = int16(f2i(float64(a3.F2[1]))), uint64(1<<(uint(1<<(a3.F0&63))&7))
v7 = r6 ^ (int(0) + v7) | a3.F3 >> ((id[uint32](uint32(3)) & uint32(3)) & 71)
for v10 := uint8(0); v10 < 2; v10++ {
a5 = int16(1<<(uint(a5)&63))
v7 = r6
}
} else {
if v12 := float64(a3.F2[uint(r6)%4]); v12 == v12 && (float64(id[int8](int8(127))) >= float64(v12 * v12)) {
if (true) {
break
}
a3.F2[0] = float64(max((id[int8](int8(3)) - int8(0)), int8(1<<(id[uint](uint(8656124206551684623))&63))))
} else {
v8 = int32(f2i(float64(float64(v12 / v12) - a3.F2[3])))
}
}
for v8 = range int32(0) {
for v15, v16 := range " \na" {
_, _ = v15, v16
if ((a3) != (a3)) {
return a3.F3 >> (id[int32](int32(0b11)) & 7) + a3.F3
}
if ((([1]string{})) != (([1]string{}))) {
continue
}
}
}
}
a3.F2[3] = float64(float64(float64((a3.F2[uint(a5)%4] / a3.F2[uint(a5)%4])) * float64(a3.F2[1] / a3.F2[uint(r6)%4])) * a3.F2[1])
var v18 p874_T1 = a3
_ = v18
r6 = int(1<<(v18.F0&7))
return
}

func p874_f19(a20 [2]uint, a21 []p874_T1, a22 [4]string) (uint32, p874_T1) {
var v23 p874_T1
_ = v23
var w24 sync.WaitGroup
var mu26 sync.Mutex
x25 := map[int]int{}
_ = x25
for i := range 8 {
w24.Add(1)
go func() {
defer w24.Done()
mu26.Lock()
defer mu26.Unlock()
x25[i%3] += i
}()
}
w24.Wait()
out("874.1", x25)
return tr("874.2", id[uint32](uint32(2)) << 1), v23
}

type p874_B32 []byte

func (b *p874_B32) Write(p []byte) (int, error) {
	*b = append(*b, p...)
	return len(p), nil
}

func p874_f27(a28 bool) int {
a28 = ((p874_T1{F2: ([4]float64{1: float64(1.0000001)}), F1: tr("874.3", id[uint64](uint64(3)))})) == ((p874_T1{^id[uint](uint(1)), id[uint64](uint64(18446744073709551615)) / (id[uint64](uint64(589244034597460037)) | 1), ([4]float64{float64(-2.25)}), id[int](int(2)) ^ int(5362272109828386062)}))
try("874.4", func() {
panic(nil)
})
for v29 := range int(3) {
_ = v29
var v31 map[[2]uint8]int8 = (map[[2]uint8]int8{})
_ = v31
a33 := id("")
_ = a33
b34 := []byte(a33)
_ = b34
for i := range b34 { b34[i] ^= 0x20 }
out("874.5", a33, string(b34), len([]rune(a33)), string([]rune(a33)) == a33)
var c35 p874_B32
fmt.Fprintf(&c35, "%v,%q", -46, a33)
fmt.Fprint(&c35, "aébc0")
out("874.6", string(c35), strings.ToUpper(string(c35[:2])))
out("874.7", strings.Map(func(r rune) rune { if r == 'a' || r > 0x7f { return -1 }; return r + 1 }, a33), strings.FieldsFunc("\U0001F600\"é", func(r rune) bool { return r == 'b' || r == ' ' }), strings.Compare(a33, ""))
}
return id[int](int(-9223372036854775808)) &^ int(9223372036854775807) * int(id[uint](uint(1)))
}

func p874_main() {
c36 := make(chan float64, 1)
_ = c36
go func() {
defer close(c36)
c36 <- id[float64](min(func() float64 { if false { return float64(0x1.8p1) }; return float64(0.5) }(), float64(id[uint32](uint32(3)))))
}()
for v38 := range c36 {
out("874.8", v38)
}
d37, okd37 := <-c36
_, _ = d37, okd37
out("874.9", d37, okd37, len(c36), cap(c36))
x39 := int32(int32(id[uint8](uint8(0o376))))
_ = x39
for _, n := range []int8{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("874.10", x39<<n, x39>>n, int32(1)<<n - 1, ^x39>>n)
}
x40 := int64(id[int64](int64(3942827374572444196)))
_ = x40
for _, n := range []uint64{0, 1, 7, 8, 31, 32, 63, 64, 127} {
out("874.11", x40<<n, x40>>n, int64(1)<<n - 1, ^x40>>n)
}
v41 := (p874_T1{F3: any(int(int(9223372036854775807))).(int) &^ int(3), F0: uint(0) | id[uint](uint(3)) % 16, F1: id[uint64](uint64(18446744073709551614)) - uint64(2) + uint64(1<<(id[uint](uint(0xfffffffffffffffe))&7))})
_ = v41
_ = v41
s42 := []int{5, 6, 7, 8}
_ = s42
out("874.14", s42[tr("874.12", 1):2+1], append(s42[:1:1+1], tr("874.13", 2)))
out("874.15", v41)
}

// program 900
type p900_T1 int

type p900_T2 int32

type p900_T3 struct {
	F0 [2]string
}

func p900_f4(a5 p900_T2, a6 p900_T3, a7 p900_T1) bool {
a5++
v8 := int(int(f2i(float64(float64(id[uint32](uint32(3921102136))) / float64(id[float64](float64(1e-3)) / id[float64](float64(0.5)))))))
_ = v8
_ = v8
var v9 int = min(int(a5 << 64), v8, +v8)
_ = v9
return (any(([1]bool)(([1]bool{})))) == (any(p900_T2(a5)))
}

func p900_f10(a11 p900_T2) (r12 bool) {
r12 = (any(p900_T2(a11 & a11))) == (any(float64(float64(id[float64](float64(0)) - float64(-7.75)))))
a11 ^= func() p900_T2 { if r12 { return a11 }; return a11 }() ^ [...]p900_T2{a11, a11}[uint(a11)%2]
return p900_f4(p900_T2(1<<(id[uint](uint(0))&63)), (p900_T3{F0: ([2]string{"\n0", "0"})}), id[p900_T1](p900_T1(-6465751180512743836)) >> (id[int16](int16(0)) & 127))
}

func p900_f13() []int {
try("900.2", func() {
x := make([]int, 3, 4)
_ = x
i, j := 5, 2
_, _ = i, j
_, _ = i, j
y := x[i:]
_ = y
out("900.1", y, cap(y))
})
var wg16 sync.WaitGroup
a17 := make([]int, 4)
_ = a17
for i := range a17 {
wg16.Add(1)
go func() { defer wg16.Done(); a17[i] = i * 2 }()
}
wg16.Wait()
out("900.3", a17)
c18, c19 := make(chan int, 1), make(chan string, 1)
_, _ = c18, c19
var n20 chan int
_ = n20
select {
case n20 <- 1:
case x := <-c18:
out("900.4", x)
default:
out("900.5", "none")
}
return ([]int{id[int](int(2)) ^ int(2), (id[int](int(9223372036854775807)) & int(1)), -id[int](int(-9223372036854775808)), func() int { if true { return int(9223372036854775807) }; return int(38) }()})
}

var p900_G21 string = func() string { if (true || true) { return string([]byte(id[string]("\u00e9a"))) }; return string(cut(fmt.Sprint(int(3)))) }()

var p900_G22 uint64 = id[uint64](uint64(0)) >> (id[uint32](uint32(0)) & 71) - (id[uint64](uint64(3)) + uint64(10564693721530634774))

type p900_O26 struct {
	f  func(int) int
	gs [2]func() p900_O26
	n  int
}

func (o *p900_O26) Add(k int) int {
	o.n += k
	return o.n
}

type p900_E36 struct{ code int }

func (e *p900_E36) Error() string { return fmt.Sprint("e", e.code) }

type p900_E37 struct {
	w error
	n string
}

func (e p900_E37) Error() string { return e.n + ": " + e.w.Error() }

func (e p900_E37) Unwrap() error { return e.w }

func p900_main() {
p900_G22 *= p900_G22 + p900_G22 | p900_G22
var v23 [][3]float64
_ = v23
for v24 := range 4 {
_ = v24
o27 := p900_O26{n: 0}
_ = o27
o27.f = o27.Add
o27.gs[1] = func() p900_O26 { o27.n *= 2; return o27 }
h28 := o27.gs[1]()
_ = h28
out("900.6", h28.n, h28.gs[0] == nil)
out("900.7", h28.f(3))
out("900.8", o27.n, h28.n)
m29 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m29
k30 := []string{"p", "q"}
_ = k30
k30f := m29["j"](k30...)
_ = k30f
out("900.9", k30f())
out("900.10", k30, m29["j"]("z")())
func(f func() int) { defer func() { out("900.11", f()) }(); out("900.12", f()) }(func() int { return o27.Add(1) })
v23 := ([1][4]uintptr{([4]uintptr{})})
_ = v23
_ = v23
v24 /= int(1<<(id[uint](uint(1)) / 7&7)) | 1
}
v32 := ([4]float64)(([4]float64{float64(p900_G22), -id[float64](float64(0x1.8p1))}))
_ = v32
p33 := &v32
_ = p33
p34 := &p33
_ = p34
**p34 = ([4]float64{v32[p900_G22%4], v32[0], float64(1e-3), v32[3]})
out("900.13", v32, *p33)
*p34 = new([4]float64)
out("900.14", p33 == &v32, *p33, *p33 == v32)
*p33, *p34 = ([4]float64{v32[p900_G22%4], float64(-7.75)}), &v32
out("900.15", *p33, p33 == *p34)
p34f := &p33[0]
_ = p34f
*p34f = v32[p900_G22%4]
out("900.16", v32)
out("900.17", v32, p900_G22, v23)
v35 := p900_T1(p900_T1(9223372036854775807))
_ = v35
_ = v35
out("900.18", v35, v23, p900_G21)
e38 := error(&p900_E36{3})
_ = e38
e39 := error(p900_E37{e38, "w"})
_ = e39
e40 := fmt.Errorf("f %w", e39)
_ = e40
var e41 *p900_E36
var e42 p900_E37
out("900.19", errors.Is(e40, e38), errors.Is(e38, e40), e38 == e38, errors.Is(e40, &p900_E36{1}))
ok43 := errors.As(e40, &e41)
_ = ok43
ok44 := errors.As(e40, &e42)
_ = ok44
out("900.20", ok43, ok44, e41.code, e42.n, e40.Error(), errors.Unwrap(e39) == e38)
try("900.21", func() { panic(e38) })
try("900.22", func() { var e *p900_E36; var x error = e; out("900.23", x == nil, e == nil); _ = x.Error() })
c45 := make(chan [4]bool, 2)
_ = c45
c45 <- ([4]bool{})
c45 <- ([4]bool{true, false})
out("900.24", len(c45), <-c45, <-c45)
var d46 <-chan [4]bool = c45
close(c45)
_, okd46 := <-d46
_, _ = 0, okd46
out("900.25", okd46)
out("900.26", v32, v23, p900_G21, v35, p900_G22)
}

// program 918
type p918_T1 struct {
	F0 bool
	F1 bool
	F2 bool
}

type p918_T2 int

type p918_T3 struct {
	F0 float64
	F1 p918_T2
}

type p918_T4 struct {
	F0 p918_T3
}

func p918_f5(a6 uintptr) [2]float32 {
v7 := ([4]uint64{})
_ = v7
_ = v7
v7[2] ^= v7[2]
a6 ^= +a6 % 7
return ([2]float32{})
}

func p918_va21(k int, xs ...float32) (int, bool, []float32) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p918_f8(a9 p918_T2, a10 map[int]p918_T1) (r11 int8, r12 int) {
var wg15 sync.WaitGroup
a16 := make([]int, 1)
_ = a16
for i := range a16 {
wg15.Add(1)
go func() { defer wg15.Done(); a16[i] = i * 6 }()
}
wg15.Wait()
out("918.1", a16)
a17 := [2]int{int(-9223372036854775808), r12 % (r12 | 1)}
_ = a17
a18, p19 := a17, &a17
_, _ = a18, p19
for i, x := range a17 {
a17[(i+1)%2] = x
}
out("918.2", a17, a18, a17 == a18, *p19 == a17)
for i, x := range p19 {
p19[(i+1)%2] = x
}
out("918.3", a17, len(p19))
func(x [2]int) { x[0] = max(r12, r12); out("918.4", x) }(a17)
out("918.5", a17)
g20 := [2][2]int{a18, *p19}
_ = g20
g20[1][0], g20[0] = g20[0][1], g20[1]
out("918.6", g20)
s22 := []float32{any(float32(float32(3))).(float32), float32((id[float32](float32(1)) + float32(1.0000001)))}
_ = s22
a23, b24, c25 := p918_va21(1, s22...)
_, _, _ = a23, b24, c25
out("918.7", a23, b24, c25, s22)
a23, b24, _ = p918_va21(1)
out("918.8", a23, b24)
a23, b24, c25 = p918_va21(0, max(id[float32](float32(-1e30)), float32(-1e30)))
out("918.9", a23, b24, c25)
out(fmt.Sprint(p918_va21(1, nil...)))
a17 = ([2]int{(int(1<<(id[uint](uint(0))&63)) * (a17[0] | r12))})
return
}

func p918_f26(a27 p918_T1, a28 []uint32, a29 []uint16)  {
a28 = func() []uint32 { if a27.F1 { return a28 }; return a28 }()
c30, d31 := make(chan int), make(chan int)
_, _ = c30, d31
go func() { for i := range 3 { c30 <- i }; close(c30) }()
go func() { for x := range c30 { d31 <- x*x + 4 }; close(d31) }()
for x := range d31 {
out("918.10", x)
}
a27 = (p918_T1{!a27.F0 && id[int](int(1)) >= int(0b11), a27.F0, a27.F0})
}

var p918_G32 []float32 = ([]float32)(nil)

func p918_main() {
a33, b34 := complex128(complex(0, 5)), complex(float64(5), 1)
_, _ = a33, b34
c35 := a33*b34
_ = c35
out("918.11", c35, a33+b34, a33-b34*2i, -a33, a33 == b34, real(c35), imag(c35) + 1, c35 / 2, a33 / (0+4i))
c35 *= a33
c35++
out("918.12", c35, any(c35) == any(a33), map[complex128]int{a33: 1}[a33])
w36 := make(chan int, 8)
_ = w36
x37 := make(chan [2]int)
_ = x37
for range 3 { go func() { s, k := 0, 0; for v := range w36 { s += v; k++ }; x37 <- [2]int{s, k} }() }
for i := range 24 { w36 <- i }
close(w36)
x37r := [3][2]int{<-x37, <-x37, <-x37}
_ = x37r
out("918.13", x37r[0][0]+x37r[1][0]+x37r[2][0], x37r[0][1]+x37r[1][1]+x37r[2][1])
v38, v39 := p918_f8((p918_T2(3) + p918_T2(1<<(id[uint](uint(1))&7))), tr("918.14", (map[int]p918_T1{29: (p918_T1{F1: true})})))
_, _ = v38, v39
_, _ = v38, v39
out("918.15", v38, v39)
v39 = func() int { if false { return v39 }; return v39 }()
out("918.16", p918_G32, v39, v38)
}

// program 979
type p979_T1 struct {
	F0 int
	F1 string
	F2 map[string]uint64
}

func p979_f2(a3 int) [2]bool {
w4 := 0
_ = w4
for w4 < 4 {
w4++
for v6 := range a3 & 3 {
_ = v6
switch {
case !((any(([4]int8)(([4]int8{3: int8(21)})))) == (any(([1]int)(([1]int{}))))):
if ((any(int8(int8(0)))) == (any(float32(float32(1e10))))) {
return ([2]bool{(true && false)})
}
default:
var v8 uint16 = uint16(65534)
_ = v8
var v9 [2][3]int64 = ([2][3]int64{([3]int64{[...]int64{int64(9223372036854775806), int64(9223372036854775807), int64(0)}[uint(a3)%3]})})
_ = v9
}
v10 := string(string([]byte(any(string(string(cut(fmt.Sprint(false))))).(string))))
_ = v10
_ = v10
v6, a3 = func() int { if true { return v6 }; return w4 }() ^ w4 >> 63, func() int { if id[uint64](uint64(2)) > uint64(2) { return w4 }; return (int(9223372036854775807) &^ w4) }()
}
for v11, v12 := range string(rune(id[int32](int32(2147483647)) | int32(2147483647))) {
_, _ = v11, v12
a3, v12 = a3, v12
}
v14 := uint64(max(id[uint64](uint64(2)), min(id[uint64](uint64(0)) % (id[uint64](uint64(2)) | 1), id[uint64](uint64(0)) * uint64(0b0)), uint64(id[uint](uint(3)))))
_ = v14
_ = v14
}
return ([2]bool{(([1]uint16{uint16(1)})) != (([1]uint16{uint16(1)}))})
}

func p979_f15() (r16 [3]string) {
v17 := int(int(f2i(float64(1.0000001))) % (int(len(r16[1])) | 1) | int(1<<(id[uint](uint(18446744073709551615))&7)))
_ = v17
_ = v17
v18 := func() [1]string { if ((([1]float32{float32(0.5)})) == (([1]float32{}))) || "bcbc\"0" < r16[2] { return ([1]string{r16[2]}) }; return ([1]string{func() string { if false { return r16[uint(v17)%3] }; return "\xff\xed\xa0\x80" }()}) }()
_ = v18
_ = v18
return
}

func p979_f19(a20 any, a21 int, a22 [][2]float32)  {
try("979.1", func() {
c := make(chan int, 1)
_ = c
close(c)
c <- 1
})
L24:
for a21 = range int(5) {
if ((((([3]float64{float64(0)})) == (([3]float64{float64(0.5), float64(3), float64(-2.25)}))) == ((([4]string{"世", "a ", "\x00"})) == (([4]string{}))))) {
continue L24
}
}
}

var p979_G25 p979_T1 = (p979_T1{int(8269424800389775403), "\U0001F600\xed\xa0\x80", (map[string]uint64{"\xff": uint64(0), "b": uint64(18446744073709551615)})})

func p979_main() {
x26 := p979_G25.F0
_ = x26
switch y27 := x26 & 7; {
case y27 < 2, y27 == 5:
out("979.2", "a", y27)
case y27 == 3:
y27 := "in"
_ = y27
out("979.3", y27)
fallthrough
default:
out("979.4", "d", y27)
}
if y27 := x26 % 3; y27 == 0 {
out("979.5", y27)
} else if y27b := y27 + 1; y27b > 1 {
out("979.6", y27, y27b)
} else {
out("979.7", y27b, y27)
}
switch y27, k := x26, any(x26); v := k.(type) {
case string, nil:
out("979.8", v, y27)
case int:
out("979.9", v+1 == y27+1)
}
const k28 = 65537
out("979.10", int32(k28), int32(65537), uint32(k28), float32(k28), float64(k28), complex64(complex(k28, 1)), complex64(k28 + 2i), k28 == 1)
const (
K29 = 1 << (iota * 8)
_
K30
K31
)
out("979.11", K29, K30, K31, fmt.Sprintf("%T", K30))
const v32 uint8 = 152
_ = v32
out("979.12", v32 / 3, v32 % 7, v32 >> 2, v32 &^ 5)
func() {
c := make(chan int)
_ = c
go func() {
defer close(c)
defer func() { out("979.13", recover()) }()
runtime.Goexit()
out("979.14")
}()
<-c
}()
f33 := func() [4]string {
x34 := int8(id[int8](int8(126)))
_ = x34
for _, n := range []int8{0, 1, 7, 8, 31, 32, 63, 64, 65} {
out("979.15", x34<<n, x34>>n, int8(1)<<n - 1, ^x34>>n)
}
switch x35 := any(map[[2]uint8]string((map[[2]uint8]string{[2]uint8{0, 1}: p979_G25.F1, [2]uint8{1, 4}: p979_G25.F1}))).(type) {
case map[[2]uint8]string:
_ = x35
case int16:
_ = x35
out("979.16", x35)
case int, [1]uint64:
out("979.17", x35)
f38 := func() (r36 bool, e37 error) {
defer out("979.18", r36)
r36 = r36
defer out("979.19", r36)
r36 = (([1]uint64{})) != (([1]uint64{}))
defer out("979.20", r36)
r36 = (id[uint16](uint16(65535)) >> id[uint](uint(18446744073709551615))) < any(uint16(uint16(0))).(uint16)
return r36, nil
}
v39, v40 := f38()
_, _ = v39, v40
out("979.21", v39, v40)
default:
out("979.22", fmt.Sprintf("%T", x35))
}
if ((any(([3]bool)(([3]bool{false, false, true})))) == (any(([3]bool)(([3]bool{false, false, false}))))) {
return ([4]string{p979_G25.F1, string(cut(string(p979_G25.F1 + p979_G25.F1))), " ", string(cut(fmt.Sprint(p979_G25.F0)))})
}
return ([4]string{"\n", string(func(s41 string, n uint) string { return s41[n%uint(len(s41)+1):] }(p979_G25.F1, id[uint](uint(18446744073709551614))))})
}
v42 := f33()
_ = v42
_ = v42
out("979.23", v42)
x43 := id[uint](uint(18446744073709551614)) << 7 | tr("979.24", id[uint](uint(0)))
_ = x43
switch y44 := x43 & 7; {
case y44 < 2, y44 == 5:
out("979.25", "a", y44)
case y44 == 3:
y44 := "in"
_ = y44
out("979.26", y44)
fallthrough
default:
out("979.27", "d", y44)
}
if y44 := x43 % 3; y44 == 0 {
out("979.28", y44)
} else if y44b := y44 + 1; y44b > 1 {
out("979.29", y44, y44b)
} else {
out("979.30", y44b, y44)
}
switch y44, k := x43, any(x43); v := k.(type) {
case string, nil:
out("979.31", v, y44)
case uint:
out("979.32", v+1 == y44+1)
}
out("979.33", v42, p979_G25)
v42, v42 = v42, v42
var v46 p979_T1 = (p979_T1{any(int(p979_G25.F0 % 7)).(int), string(func(s45 string, n uint) string { return s45[n%uint(len(s45)+1):] }(string(rune(id[int32](int32(1)))), id[uint](uint(18446744073709551615)) >> (id[int32](int32(3)) & 63))), (map[string]uint64{"é": uint64(18446744073709551615)})})
_ = v46
out("979.34", p979_G25, v46, v42)
v46.F1 += v42[0]
v46.F1 = string(cut(string(v46.F1)))
out("979.35", v42, p979_G25, v46)
out("979.36", v42, v46, p979_G25)
}

// program 999
type p999_T1 uint16

func p999_f2(a3 uintptr, a4 [2]int) p999_T1 {
L6:
for v5 := range int(4) {
_ = v5
a4[1] = a4[0]
if (min(a4[uint(v5)%2], a4[0]) == a4[uint(v5)%2] + int(9223372036854775807)) {
break L6
}
}
a3, a3 = a3, a3
L9:
for v7, v8 := range a4 {
_, _ = v7, v8
w10 := 0
_ = w10
for {
w10++
if w10 > 3 {
break
}
v7, a3 = a4[a3%2], uintptr(1<<(uint(1<<(id[uint](uint(18446744073709551615))&63))&7))
}
if (any(bool((([3]int16{1: int16(-32768)})) == (([3]int16{})))).(bool)) {
continue L9
}
if ((([1]int{})) != (([1]int{}))) {
continue L9
}
}
L15:
for v12, v13 := range string(cut(string(string(rune(id[int32](int32(2147483646)))) + string(func(s14 string, n uint) string { return s14[n%uint(len(s14)+1):] }(" \"\xc3", id[uint](uint(18446744073709551615))))))) {
_, _ = v12, v13
if (!(!true)) {
continue L15
}
if (id[uintptr](uintptr(2)) + uintptr(1) < func() uintptr { if true { return a3 }; return a3 }()) {
continue
}
}
return [...]p999_T1{id[p999_T1](p999_T1(65535)) >> 7, (id[p999_T1](p999_T1(65535)) - p999_T1(0))}[a3%2]
}

type p999_M25 int32

func (m p999_M25) Val(x int32) p999_M25 { return p999_M25(int32(len(id[string]("abc")))) }

func (m *p999_M25) Inc() *p999_M25 {
	*m += 3
	return m
}

func (m *p999_M25) Do(x int32) { v := *m; { m := v; _ = m; *(&v) = p999_M25(x >> 31) }; *m = v }

type p999_N31 int

type p999_S32 struct {
	A p999_N31
	b int
	C []p999_N31
	D map[string]p999_N31
	E any
	F *int
}

type p999_I33 struct{ x int }

func (i p999_I33) String() string { return fmt.Sprintf("<%d>", i.x) }

func p999_f16()  {
func() {
defer func() { out("999.1", recover()); out("999.2", recover()) }()
defer func() { panic(fmt.Sprint("two ", id[int](int(3)) >> (id[int64](int64(1)) & 127))) }()
panic("one")
}()
m17 := map[[2]uint8][3]int{[2]uint8{0, 4}: ([3]int{}), [2]uint8{1, 0}: ([3]int{int(9223372036854775807), int(34)})}
_ = m17
v18, v19 := m17[[2]uint8{2, 5}]
_, _ = v18, v19
out("999.3", v18, v19)
out("999.4", len(m17))
n20 := 0
_ = n20
for k, v := range m17 {
_, _ = k, v
n20 += len(fmt.Sprint(k, v))
}
out("999.5", n20, len(m17))
switch x21 := any(string(string(func(s22 string, n uint) string { return s22[n%uint(len(s22)+1):] }("0\xff\xe4\xb8", id[uint](uint(18446744073709551615)))))).(type) {
case map[[2]uint8]int:
_ = x21
m23 := map[uint]int{46: v18[2] >> id[uint64](uint64(0)), 44: int(f2i(float64(-7.75)))}
_ = m23
m23[44] = v18[1]
delete(m23, 42)
out("999.6", len(m23))
out("999.7", m23)
n24 := 0
_ = n24
for k, v := range m23 {
_, _ = k, v
n24 += len(fmt.Sprint(k, v))
delete(m23, k)
}
out("999.8", n24, len(m23))
case int16:
_ = x21
out("999.9", x21)
m26 := p999_M25(id[int32](int32('M')) + int32(3))
_ = m26
g27, h28 := m26.Val, m26.Inc
_, _ = g27, h28
var i29 any = m26
m26.Inc().Inc()
h28()
m26.Do(id[int32](int32(24)) % (id[int32](int32(1)) | 1))
out("999.10", m26, g27(2), i29, i29 == any(m26), i29.(p999_M25).Val(1))
out("999.11", (*p999_M25).Inc(&m26) == &m26)
out("999.12", m26)
for _, f := range []func(int32) p999_M25{m26.Val, m26.Val} {
m26++
out("999.13", f(1))
}
{
defer func(f func(int32) p999_M25) { out("999.14", f(1)) }(m26.Val)
m26--
}
default:
out("999.15", fmt.Sprintf("%T", x21))
}
v34 := p999_S32{p999_N31(v18[2]), int(len(id[string](""))), []p999_N31{1, 2}, map[string]p999_N31{"k": 3}, p999_I33{4}, nil}
_ = v34
fmt.Printf("%s %+v\n", "999.16", v34)
fmt.Printf("%s %T\n", "999.17", v34)
fmt.Printf("%s %T %T %T %T\n", "999.18", v34.A, v34.C, v34.D, v34.E)
fmt.Printf("%s %e\n", "999.19", 123456.789)
fmt.Printf("%s %U\n", "999.20", '\u4e16')
}

type p999_E35 struct{ code int }

func (e *p999_E35) Error() string { return fmt.Sprint("e", e.code) }

type p999_E36 struct {
	w error
	n string
}

func (e p999_E36) Error() string { return e.n + ": " + e.w.Error() }

func (e p999_E36) Unwrap() error { return e.w }

func p999_g47[T integer](x, y T, n int) T {
n = int(len(string(func(s48 string, n uint) string { return s48[n%uint(len(s48)+1):] }("", (id[uint](uint(0)) >> 31)))))
n = id[int](int(9223372036854775806)) % (n | 1) &^ func() int { if false { return n }; return n }() / (int(1<<(id[uint](uint(0))&7)) | 1)
for v49 := int(0); v49 < 3; v49++ {
var v51 uintptr = uintptr(1<<((id[uint](uint(3)) + uint(0)) << (func() int32 { if true { return int32(2) }; return int32(1) }() & 63)&7))
_ = v51
}
return x
}

func p999_va59(k int, xs ...float32) (int, bool, []float32) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

func p999_g76[S ~[]E, E, R any](s S, f func(int, E) R, keep func(R) bool) (r []R, n int) {
	for i, e := range s {
		if x := f(i, e); keep == nil || keep(x) {
			r = append(r, x)
		} else {
			n++
		}
	}
	return
}

func p999_main() {
func() {
defer func() { out("999.21", recover()); out("999.22", recover()) }()
defer func() { panic(fmt.Sprint("two ", id[int](int(2)) % (id[int](int(70)) | 1))) }()
panic("one")
}()
e37 := error(&p999_E35{2})
_ = e37
e38 := error(p999_E36{e37, "w"})
_ = e38
e39 := fmt.Errorf("f %w", e38)
_ = e39
var e40 *p999_E35
var e41 p999_E36
out("999.23", errors.Is(e39, e37), errors.Is(e37, e39), e37 == e37, errors.Is(e39, &p999_E35{1}))
ok42 := errors.As(e39, &e40)
_ = ok42
ok43 := errors.As(e39, &e41)
_ = ok43
out("999.24", ok42, ok43, e40.code, e41.n, e39.Error(), errors.Unwrap(e38) == e37)
try("999.25", func() { panic(e39) })
try("999.26", func() { var e *p999_E35; var x error = e; out("999.27", x == nil, e == nil); _ = x.Error() })
for v44, v45 := range seq2[[4]uint64]() {
_, _ = v44, v45
defer out("999.28", v44)
v45 = ([4]uint64{v45[3], v45[2]})
}
out("999.29", p999_g47[int32](max(id[int32](int32(1)), int32(1)), any(int32(int32(3))).(int32), id[int](int(3)) >> 1))
out("999.30", p999_g47[int64]((id[int64](int64(15)) + int64(3)), int64(id[int](int(9223372036854775806))), id[int](int(2)) << (id[int32](int32(-2147483648)) & 127)))
out("999.31", p999_g47[uint16](id[uint16](uint16(0x2)), uint16(0o1), id[int](int(2)) << (id[uint32](uint32(3)) & 71)))
for v52, v53 := range [...]string{"\xed\xa0\x80\xff", "\"", any(string("bc\xed\xa0\x80xyz\x00")).(string)}[2] {
out("999.32", v52, v53)
a55 := [4]int32{int32(id[int32](int32(1))), v53, v53, v53}
_ = a55
a56, p57 := a55, &a55
_, _ = a56, p57
for i, x := range a55 {
a55[(i+1)%4] = x
}
out("999.33", a55, a56, a55 == a56, *p57 == a55)
for i, x := range p57 {
p57[(i+1)%4] = x
}
out("999.34", a55, len(p57))
func(x [4]int32) { x[0] = v53; out("999.35", x) }(a55)
out("999.36", a55)
g58 := [2][4]int32{a56, *p57}
_ = g58
g58[1][0], g58[0] = g58[0][1], g58[1]
out("999.37", g58)
}
s60 := []float32{float32(id[float32](float32(0x1.8p1)) + float32(0.5)), float32(id[float32](float32(1e10)) * float32(0.1))}
_ = s60
a61, b62, c63 := p999_va59(1, s60...)
_, _, _ = a61, b62, c63
out("999.38", a61, b62, c63, s60)
a61, b62, _ = p999_va59(1)
out("999.39", a61, b62)
a61, b62, c63 = p999_va59(0, float32(id[float32](float32(1e10)) / id[float32](float32(3))))
out("999.40", a61, b62, c63)
out(fmt.Sprint(p999_va59(1, nil...)))
f66 := func() (r64 int, e65 error) {
defer func() { r64 = (r64 >> id[uint8](uint8(1))) << ((id[int64](int64(9223372036854775807)) ^ int64(9223372036854775806)) & 7) }()
defer func() { if x := recover(); x != nil { e65 = fmt.Errorf("r %v", x) } }()
return any(int(int(1) ^ r64)).(int), nil
}
v67, v68 := f66()
_, _ = v67, v68
out("999.41", v67, v68)
x69 := int8(int8(id[uint32](uint32(3))))
_ = x69
for _, n := range []int{0, 1, 7, 8, 31, 32, 63, 64, 100} {
out("999.42", x69<<n, x69>>n, int8(1)<<n - 1, ^x69>>n)
}
f72 := func() (r70 string, e71 error) {
for v73 := range 3 {
defer func() { out("999.43", v73, r70) }()
}
defer out("999.44", r70)
r70 = string([]byte(r70))
return "\x000bc", nil
}
v74, v75 := f72()
_, _ = v74, v75
out("999.45", v74, v75)
r77, n78 := p999_g76([]float32{max(id[float32](float32(1e-3)), float32(1.0000001)), float32(id[float32](float32(1e-3)) - float32(16777217)), float32((id[float32](float32(1e-3)) + float32(1.0000001)))}, func(i int, e float32) uintptr { return min(-id[uintptr](uintptr(2)), uintptr(id[uint32](uint32(1457438023)))) }, func(q uintptr) bool { return (id[uint16](uint16(65535)) <= uint16(1) || (true || false)) })
_, _ = r77, n78
out("999.46", r77, n78, len(r77))
}

// program 1011
type p1011_T1 struct {
	F0 int16
	F1 [1]uint16
	F2 int16
}

func p1011_f2(a3 float64) string {
v4 := uint(any(uint(max(id[uint](uint(0)), uint(3)))).(uint) &^ uint(18446744073709551614))
_ = v4
_ = v4
a3 = float64(max(float64(a3 - a3), a3) * float64(id[uint64](uint64(1))))
return string(cut(fmt.Sprint((id[uint16](uint16(0b1111111111111111)) | uint16(0o125352)))))
}

func p1011_f5(a6 string, a7 string) string {
a6 = string(cut(fmt.Sprint(string(cut(fmt.Sprint(id[int](int(98)) != int(2)))))))
var v8 bool
_ = v8
v8 = [...]bool{v8, int64(id[int32](int32(0))) < id[int64](int64(-9223372036854775808)) ^ int64(-2453640826503838575)}[0]
return string(cut(string("\t0\xffxyz" + a7)))
}

func p1011_f9(a10 p1011_T1)  {
a10.F1[0] = a10.F1[0]
s11 := [][2]float32{([2]float32{}), ([2]float32{}), ([2]float32{float32(16777217)}), ([2]float32{float32(-7.75)}), ([2]float32{float32(1e-3), float32(1)})}
_ = s11
s12 := s11[3:4:4]
_ = s12
out("1011.1", s12, len(s12), cap(s12))
c14 := cap(s12)
_ = c14
s12 = append(s12, ([2]float32{0: float32(3)}), ([2]float32{1: float32(3)}))
if len(s12) > c14 {
s12 = clip(s12)
}
out("1011.2", s11, s12, len(s12), cap(s12))
s13 := append([][2]float32(nil), s12...)
_ = s13
_ = s13
a15 := byFloat32{{float32(id[float32](float32(1.0000001)) / id[float32](float32(3))), 0}, {-id[float32](float32(1)), 1}, {float32((id[float32](float32(16777217)) + float32(-1e30))), 2}, {float32((id[float32](float32(0)) * float32(0.5))), 3}, {float32(id[float32](float32(1e-3)) * float32(-1e30)), 4}, {float32(id[int8](int8(-49))), 5}, {-id[float32](float32(1.0000001)), 6}}
_ = a15
sort.Sort(sort.Reverse(a15))
out("1011.3", a15)
out("1011.4", sort.Search(1, func(i int) bool { return i*i >= 169 }))
}

func p1011_main() {
x16 := int64(id[int64](int64(0)) &^ int64(-9223372036854775808) &^ (id[int64](int64(0)) &^ int64(-56)))
_ = x16
out("1011.5", x16, uint(x16), uint32(uint(x16)), int16(uint32(uint(x16))))
out("1011.6", float32(x16), float64(x16), float32(float64(x16)))
x17 := float32(x16) / 3
_ = x17
out("1011.7", x17, float32(x17), float64(x17), int64(int32(f2i(float64(x17)))), uint8(f2i(float64(x17))))
c18 := make(chan int, 3)
_ = c18
c18 <- 1; c18 <- 2; c18 <- 3
out("1011.8", <-c18*100 + <-c18*10 + <-c18)
v19 := (p1011_T1{int16(1<<(id[uint](uint(1))&7)) - ^id[int16](int16(0)), ([1]uint16{id[uint16](uint16(0xed01)) & uint16(0o3)}), id[int16](int16(2)) ^ int16(0) | (id[int16](int16(1)) - int16(-32768))})
_ = v19
_ = v19
v20 := uint((id[uint](uint(0x0)) ^ uint(18446744073709551614)) << 64)
_ = v20
p21 := &v20
_ = p21
p22 := &p21
_ = p22
**p22 = uint(len(id[string]("0bc\xe4\xb8")))
out("1011.9", v20, *p21)
*p22 = new(uint)
out("1011.10", p21 == &v20, *p21, *p21 == v20)
*p21, *p22 = v20, &v20
out("1011.11", *p21, p21 == *p22)
var wg25 sync.WaitGroup
var mu27 sync.Mutex
a26 := 0
_ = a26
for i := range 4 {
wg25.Go(func() { mu27.Lock(); defer mu27.Unlock(); a26 += i })
}
wg25.Wait()
out("1011.12", a26)
out("1011.13", v19, v20)
}

// program 1019
type p1019_T1 uint32

func p1019_f2(a3 bool, a4 [3]int) float64 {
a4[1] &^= int(id[uint32](uint32(0)) + uint32('@'))
var v5 float64 = float64(id[uintptr](uintptr(1)))
_ = v5
return float64(float64(v5 + float64(-1e30)))
}

func p1019_f6(a7 p1019_T1, a8 p1019_T1, a9 [2]float64) p1019_T1 {
var v10 string
_ = v10
v10 = v10
a9[1] = func() float64 { if int(0x2) != any(int(int(-5674890838410342116))).(int) { return float64(a9[a8%2] * a9[a7%2]) }; return func() float64 { if (false != true) { return float64(id[uint64](uint64(43))) }; return min(a9[a8%2], a9[1]) }() }()
if (any(string(v10))) != (any(int32(int32(1)))) {
for v11, v12 := int64(0), int64(10); v11 < v12; v11, v12 = v11+1, v12-1 {
for v14 := range 5 {
_ = v14
a9[0] = a9[0]
}
a9[0] = max(a9[1], a9[0])
}
a9[a8%2] = -id[float64](float64(16777217))
}
a7--
return (a7 + a8) &^ (a7 ^ a8)
}

func p1019_f16(a17 any, a18 int64, a19 [2]float32) (uint, int) {
v20 := int(id[int](int(3)) << (id[int32](int32(2)) & 63) >> (id[uint8](uint8(2)) * uint8(2) & 71))
_ = v20
p21 := &v20
_ = p21
p22 := &p21
_ = p22
**p22 = v20 - v20
out("1019.1", v20, *p21)
*p22 = new(int)
out("1019.2", p21 == &v20, *p21, *p21 == v20)
*p21, *p22 = min(v20, int(2)), &v20
out("1019.3", *p21, p21 == *p22)
s23 := string([]byte(string(func(s25 string, n uint) string { return s25[n%uint(len(s25)+1):] }("a\xff\xc3 ", id[uint](uint(2))))))
_ = s23
b24 := []byte(s23)
_ = b24
for i := range b24 { b24[i] ^= 179 }
out("1019.4", s23, string(b24), len([]rune(string(b24))), []rune(s23), string(b24) < s23)
for i, c := range string(b24) {
out("1019.5", i, c, string(c), string(b24)[i])
}
return [...]uint{uint(0), uint(18446744073709551615)}[uint(a18)%2] &^ [...]uint{uint(0), uint(0b1), uint(18446744073709551614)}[uint(a18)%3], tr("1019.6", v20 &^ int(-9223372036854775808))
}

func p1019_main() {
a27, b28 := complex128(complex(5, -3)), complex(float64(-1), -7)
_, _ = a27, b28
c29 := a27*b28
_ = c29
out("1019.7", c29, a27+b28, a27-b28*2i, -a27, a27 == b28, real(c29), imag(c29) + 1, c29 / 2, a27 / (0+4i))
c29 *= a27
c29++
out("1019.8", c29, any(c29) == any(a27), map[complex128]int{a27: 1}[a27])
v30 := p1019_T1(p1019_T1(len(func() string { if true { return " " }; return "bcxyz世\t" }())))
_ = v30
p31 := &v30
_ = p31
p32 := &p31
_ = p32
**p32 = (v30 * p1019_T1(4294967295))
out("1019.9", v30, *p31)
*p32 = new(p1019_T1)
out("1019.10", p31 == &v30, *p31, *p31 == v30)
*p31, *p32 = v30, &v30
out("1019.11", *p31, p31 == *p32)
out("1019.12", v30)
v30 = ^p1019_f6(func() p1019_T1 { if true { return v30 }; return v30 }(), v30 << (id[int8](int8(-120)) & 63), ([2]float64{float64(3), float64(-2.25)}))
v33, v34 := p1019_f16(any(p1019_T1(v30)), int64(f2i(float64(1e-3))) % (id[int64](int64(2)) | 1), ([2]float32{float32(id[float32](float32(-1e30)) / id[float32](float32(0x1.8p1))), float32(id[float32](float32(0)) - float32(-1e30))}))
_, _ = v33, v34
_, _ = v33, v34
out("1019.13", v33, v34)
out("1019.14", v33, v30, v34)
a35 := byString{{string([]byte(id[string](""))), 0}, {string([]byte(id[string]("\"\U0001F600"))), 1}, {string(cut(string(id[string]("\"xyz") + "0世"))), 2}, {string(cut(fmt.Sprint(int16(32766)))), 3}, {string(cut(string(id[string]("xyz0\x00") + "\xed\xa0\x80"))), 4}}
_ = a35
sort.Stable(a35)
out("1019.15", a35)
out("1019.16", sort.Search(6, func(i int) bool { return i*i >= 15 }))
out("1019.17", v34, v30, v33)
}

// program 1070
type p1070_T1 struct {
	F0 uintptr
	F1 string
	F2 [2]int
	F3 [3]string
}

type p1070_T2 struct {
	F0 int64
	F1 p1070_T1
	F2 p1070_T1
	F3 map[[2]uint8]p1070_T1
}

type p1070_T3 struct {
	F0 int
	F1 [1]int
	F2 p1070_T1
}

func p1070_f4(a5 [1]float32, a6 float32) p1070_T3 {
return (p1070_T3{F1: ([1]int{}), F2: (p1070_T1{F0: uintptr(18446744073709551615), F2: ([2]int{int(0x0)}), F3: ([3]string{"\u00e9", "éa世", ""})}), F0: id[int](int(-64)) % (id[int](int(2)) | 1)})
}

type p1070_I13 interface{ Area(int) int }

type p1070_A14 struct{ w, h int }

func (a p1070_A14) Area(k int) int { return a.w*a.h + k }

type p1070_B15 struct{ r []int }

func (b *p1070_B15) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }

type p1070_F16 func(int) int

func (f p1070_F16) Area(k int) int { return f(k) * 2 }

func p1070_g24[T ordered](a, b T, rest ...T) (lo, hi, sum T) {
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

func p1070_f7() (r8 int, r9 int8) {
for v10, v11 := range "\xc3\n\x00" {
out("1070.1", v10, v11)
x17 := []p1070_I13{p1070_A14{3, 4}, &p1070_B15{}, (*p1070_B15)(nil), p1070_F16(func(k int) int { return k + 9 }), nil}
_ = x17
for i, x18 := range x17 {
switch y := x18.(type) {
case nil:
out("1070.2", i, y == nil)
case p1070_A14:
y.w++
out("1070.3", i, y.w, y.Area(1), x18.Area(1), x18 == p1070_I13(p1070_A14{1, 2}))
case *p1070_B15:
out("1070.4", i, y == nil, x18 == nil, y.Area(2), x18.Area(3), x18 == x18)
default:
out("1070.5", i, x18.Area(4))
}
}
try("1070.6", func() { out("1070.7", x17[4] == x17[3]) })
_, o19 := any(p1070_B15{}).(p1070_I13)
_, _ = 0, o19
out("1070.8", o19)
}
for v20 := range seq("1070.9", 0) {
_ = v20
var v23 int
_ = v23
if ((([3]int32{1: int32(3)})) == (([3]int32{int32(-2147483648), int32(2147483647), int32(-2147483648)})) || (true || true)) {
r8, r9 = id[int](int(-67)) / (id[int](int(6482793744879683143)) | 1) ^ int(id[uint8](uint8(0b0))), [...]int8{r9, r9 | r9}[uint(v20)%2]
} else if (((p1070_T3{F1: ([1]int{v20}), F0: int(-8732696287735567251), F2: (p1070_T1{uintptr(18446744073709551615), "\xffé", ([2]int{}), ([3]string{2: " \xed\xa0\x80"})})})) != (p1070_f4(([1]float32{}), float32(0.5)))) {
r25, r26, r27 := p1070_g24(r9, r9 >> (id[uint8](uint8(0)) & 71))
_, _, _ = r25, r26, r27
out("1070.10", r25, r26, r27)
r28, r29, r30 := p1070_g24(id[uint64](uint64(0)) + uint64(0b1111111111111111111111111111111111111111111111111111111111111110), id[uint64](uint64(18446744073709551615)) << (id[int32](int32(2147483646)) & 7), id[uint64](uint64(0)) / (id[uint64](uint64(0)) | 1), uint64(3))
_, _, _ = r28, r29, r30
out("1070.11", r28, r29, r30)
try("1070.13", func() {
var k func(int) bool
for i := range func(y func(int) bool) { k = y; y(1) } {
out("1070.12", i)
}
k(3)
})
} else {
r8 &= (v23 << uint8(1<<(id[uint](uint(0))&63)))
}
}
a31, b32 := complex128(complex(7, 5)), complex(float64(-3), -6)
_, _ = a31, b32
c33 := a31*b32
_ = c33
out("1070.14", c33, a31+b32, a31-b32*2i, -a31, a31 == b32, real(c33), imag(c33) + 1, c33 / 2, a31 / (0+4i))
c33 *= a31
c33++
out("1070.15", c33, any(c33) == any(a31), map[complex128]int{a31: 1}[a31])
d34 := make(chan string, 4)
_ = d34
go func() {
defer close(d34)
defer func() { d34 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d34 <- "inner" }(); panic("p") }()
d34 <- "after"
}()
for x := range d34 { out("1070.16", x) }
return
}

var p1070_G35 bool = (([2]uint16{uint16(0o2), uint16(0)})) == (func() [2]uint16 { if false { return ([2]uint16{}) }; return ([2]uint16{1: uint16(65535)}) }())

type p1070_M36 int8

func (m p1070_M36) Val(x int8) p1070_M36 { return p1070_M36(int8(1<<(uint(id[uint8](uint8(3)))&63))) }

func (m *p1070_M36) Inc() *p1070_M36 {
	*m += 3
	return m
}

func (m *p1070_M36) Do(x int8) { v := *m; { m := v; _ = m; *(&v) = p1070_M36(func() int8 { if false || true { return int8(1<<(id[uint](uint(0x2))&63)) }; return int8(m) | x }()) }; *m = v }

func (m p1070_M36) String() string { return fmt.Sprintf("<%d>", int8(m)) }

func p1070_va48(k int, xs ...[2]uint32) (int, bool, [][2]uint32) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

type p1070_M53 uint16

func (m p1070_M53) Val(x uint16) p1070_M53 { return p1070_M53(uint16(0b1000010)) }

func (m *p1070_M53) Inc() *p1070_M53 {
	*m += 3
	return m
}

func (m *p1070_M53) Do(x uint16) { v := *m; { m := v; _ = m; *(&v) = p1070_M53((uint16(65534) | uint16(m)) % (uint16(m) | 1)) }; *m = v }

func (m p1070_M53) String() string { return fmt.Sprintf("<%d>", uint16(m)) }

func p1070_main() {
out("1070.17", p1070_G35)
m37 := p1070_M36(^id[int8](int8(-41)))
_ = m37
g38, h39 := m37.Val, m37.Inc
_, _ = g38, h39
var i40 any = m37
m37.Inc().Inc()
h39()
m37.Do(id[int8](int8(127)) >> (id[uint32](uint32(0b11111111111111111111111111111111)) & 71))
out("1070.18", m37, g38(2), i40, i40 == any(m37), i40.(p1070_M36).Val(1))
out("1070.19", (*p1070_M36).Inc(&m37) == &m37)
out("1070.20", m37)
for _, f := range []func(int8) p1070_M36{m37.Val, m37.Val} {
m37++
out("1070.21", f(1))
}
{
defer func(f func(int8) p1070_M36) { out("1070.22", f(1)) }(m37.Val)
m37--
}
out("1070.23", p1070_G35)
try("1070.25", func() {
var x any = tr("1070.24", id[any](any(p1070_T1((p1070_T1{F0: uintptr(3), F1: "世\xe4\xb8"})))))
_ = x.(fmt.Stringer)
})
out("1070.26", p1070_G35)
try("1070.29", func() {
for i := range func(y func(int) bool) { defer func() { out("1070.27", fmt.Sprint(recover())) }(); y(1); y(2) } {
if i == 9 { panic("body") }
out("1070.28", i)
}
})
v42, v43 := p1070_f7()
_, _ = v42, v43
_, _ = v42, v43
out("1070.30", v42, v43)
out("1070.31", v42, v43, p1070_G35)
v43, v43 = v43 * v43 ^ v43, int8((id[uint16](uint16(2)) - uint16(1)))
out("1070.32", v42, p1070_G35, v43)
d44 := make(chan string, 4)
_ = d44
go func() {
defer close(d44)
defer func() { d44 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d44 <- "inner" }(); panic("p") }()
d44 <- "after"
}()
for x := range d44 { out("1070.33", x) }
var v45 *p1070_T3 = ptrto((p1070_T3{v42, ([1]int{v42}), (p1070_T1{F1: "", F2: ([2]int{v42, v42})})}))
_ = v45
v46, v47 := p1070_f7()
_, _ = v46, v47
_, _ = v46, v47
out("1070.34", v46, v47)
s49 := [][2]uint32{([2]uint32{1: uint32(958947650)}), ([2]uint32{uint32(0)})}
_ = s49
a50, b51, c52 := p1070_va48(1, s49...)
_, _, _ = a50, b51, c52
out("1070.35", a50, b51, c52, s49)
a50, b51, _ = p1070_va48(1)
out("1070.36", a50, b51)
a50, b51, c52 = p1070_va48(0, ([2]uint32{0: uint32(0)}))
out("1070.37", a50, b51, c52)
out(fmt.Sprint(p1070_va48(1, nil...)))
m54 := p1070_M53(id[uint16](uint16(0)) >> (id[int32](int32(-2147483648)) & 63))
_ = m54
g55, h56 := m54.Val, m54.Inc
_, _ = g55, h56
var i57 any = m54
m54.Inc().Inc()
h56()
m54.Do(id[uint16](uint16('Y')) - uint16(0))
out("1070.38", m54, g55(2), i57, i57 == any(m54), i57.(p1070_M53).Val(1))
out("1070.39", (*p1070_M53).Inc(&m54) == &m54)
out("1070.40", m54)
for _, f := range []func(uint16) p1070_M53{m54.Val, m54.Val} {
m54++
out("1070.41", f(1))
}
{
defer func(f func(uint16) p1070_M53) { out("1070.42", f(1)) }(m54.Val)
m54--
}
c59, c60 := make(chan int, 1), make(chan string, 1)
_, _ = c59, c60
var n61 chan int
_ = n61
c59 <- 1
select {
case c59 <- tr("1070.43", 2):
out("1070.44")
case c60 <- tr("1070.45", "s"):
out("1070.46", len(c59), <-c60)
}
out("1070.47", p1070_G35, v43, v46)
out("1070.48", v42, v43, p1070_G35, v47, v46)
}

// program 1081
type p1081_T1 struct {
	F0 string
}

type p1081_T2 struct {
	F0 p1081_T1
}

type p1081_T3 float32

func p1081_f4(a5 [3]int, a6 [3]uint16, a7 uint16) p1081_T2 {
a6 = func() [3]uint16 { if any(bool(id[uint](uint(12)) != uint(18446744073709551615))).(bool) { return ([3]uint16{uint16(1) & a7, func() uint16 { if true { return a7 }; return a7 }()}) }; return a6 }()
switch (((int(id[int8](int8(-31))) | (a5[2] - a5[a7%3])) & 3)) {
case 1, a5[a7%3] | a5[0]:
a6[0], a7 = uint16((id[int64](int64(9223372036854775807)) & int64(0b0))), (a6[1] / 7 * (a7 % 5))
case 3:
a5 = ([3]int{(a5[a7%3] + a5[a7%3]) % 9223372036854775807})
case 2, 0:
a5 = func() [3]int { if true && true && id[float64](float64(-7.75)) > float64(-2.25) { return func() [3]int { if (id[string]("\u00e9\xe4\xb8\xff") != "\x00\"") { return ([3]int{a5[a7%3]}) }; return a5 }() }; return ([3]int{int(1<<(id[uint](uint(2))&7))}) }()
a7 = uint16(65535) & (a7 ^ (a7 | a6[a7%3]))
}
L10:
for v8, v9 := uint8(0), uint8(2); v8 < v9; v8, v9 = v8+1, v9-1 {
for v11, v12 := range a5 {
_, _ = v11, v12
for v12 = range int(4) {
if (!(a7 >= uint16(24548))) {
break L10
}
v16 := true
_ = v16
_ = v16
}
}
}
for v17 := range a6 {
_ = v17
v20 := ([1]int64{})
_ = v20
_ = v20
}
return (p1081_T2{(p1081_T1{F0: "é"})})
}

func p1081_f21(a22 [4]float32, a23 any) (r24 []bool) {
a25 := []int{id[int](int(3)) * int(0), int(f2i(float64(1e-3))), int(0x3c2a021bc23b46af), id[int](int(2)) / (id[int](int(2)) | 1)}
_ = a25
b26 := [3]int{1, 2, 3}
_ = b26
for i, x := range a25 {
a25 = a25[:1]
out("1081.1", i, x)
}
out("1081.2", a25)
for i, x := range &b26 {
b26[2-i] += x
out("1081.3", i, x)
}
out("1081.4", b26)
var i27 struct { k int; v [2]int }
for i27.k, i27.v[i27.k%2] = range b26 {
if i27.k == 1 { break }
}
out("1081.5", i27)
d28 := make(chan string, 4)
_ = d28
go func() {
defer close(d28)
defer func() { d28 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d28 <- "inner" }(); return }()
d28 <- "after"
}()
for x := range d28 { out("1081.6", x) }
return ([]bool{id[int32](int32(0o17777777777)) != int32(3), true, !false, (([3]int32{int32(-2147483648)})) != (([3]int32{int32(2147483647), int32(0), int32(2147483646)}))})
}

type p1081_O37 struct {
	f  func(int) int
	gs [2]func() p1081_O37
	n  int
}

func (o *p1081_O37) Add(k int) int {
	o.n += k
	return o.n
}

type p1081_R42 interface{ Read(n int) string }

type p1081_I45 interface {
	p1081_R42
	Close() error
}

type p1081_D43 struct {
	p1081_R42
	log []string
}

func (d *p1081_D43) Close() error {
	d.log = append(d.log, "close")
	return nil
}

type p1081_T44 string

func (t p1081_T44) Read(n int) string { return string(t[min(n, len(t)):]) }

func p1081_f29(a30 [3]int64, a31 int32, a32 [1]float32)  {
for _, v34 := range a32 {
_ = v34
v36 := (map[[2]uint8]int{[2]uint8{0, 3}: int(0)})
_ = v36
_ = v36
if (id[int64](int64(-2720166300003718914)) % (a30[0] | 1) <= a30[uint(a31)%3] - a30[1]) {
continue
}
o38 := p1081_O37{n: 1}
_ = o38
o38.f = o38.Add
o38.gs[1] = func() p1081_O37 { o38.n *= 2; return o38 }
h39 := o38.gs[1]()
_ = h39
out("1081.7", h39.n, h39.gs[0] == nil)
out("1081.8", h39.f(7))
out("1081.9", o38.n, h39.n)
m40 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m40
k41 := []string{"p", "q"}
_ = k41
k41f := m40["j"](k41...)
_ = k41f
out("1081.10", k41f())
out("1081.11", k41, m40["j"]("z")())
func(f func() int) { defer func() { out("1081.12", f()) }(); out("1081.13", f()) }(func() int { return o38.Add(1) })
}
try("1081.15", func() {
x := []int{1, 2, 3}
_ = x
y := int(1<<(id[uint](uint(3))&63))
_ = y
defer func() { out("1081.14", x, y) }()
i := (int(1<<(id[uint](uint(3))&63))) & 3
_ = i
y, x[i], x[0] = 7, 8, 9
})
d46 := &p1081_D43{p1081_R42: p1081_T44("hello")}
_ = d46
var i47 p1081_I45 = d46
out("1081.16", i47.Read(3))
a48 := i47.Close()
_ = a48
out("1081.17", a48, d46.log)
x49, ok50 := p1081_R42(d46.p1081_R42).(p1081_I45)
_, _ = x49, ok50
out("1081.18", ok50, x49 == nil)
d46.p1081_R42 = d46.p1081_R42
try("1081.19", func() { out("1081.20", i47.Read(0)) })
try("1081.21", func() { out("1081.22", any(d46).(fmt.Stringer) == nil) })
switch z := any(d46).(type) { case interface{ Foo() }: out("1081.23", "foo"); case p1081_I45, error: out("1081.24", z != nil); default: out("1081.25", "none") }
var v51 [1]p1081_T2 = ([1]p1081_T2{})
_ = v51
}

func p1081_f52(a53 map[string][4]bool, a54 p1081_T3, a55 p1081_T2)  {
type T56 struct {
A uintptr
B uint
C struct{ D, E int8 }
}
l57 := T56{A: id[uintptr](uintptr(2)) &^ uintptr(3), B: ^id[uint](uint(0b10))}
_ = l57
l58 := l57
_ = l58
l58.C.D, l58.C.E = 5, l58.C.D
out("1081.26", l57 == l58, l57, l58, fmt.Sprintf("%T %+v", l57, l58))
l57n := struct{ A uintptr; B []uint }{id[uintptr](uintptr(2)) * uintptr(18446744073709551615), []uint{^id[uint](uint(0))}}
_ = l57n
out("1081.27", l57n)
l58p := [...]*T56{&l57, {}, nil}
_ = l58p
l58p[0].C.E = 9
out("1081.28", l57.C, *l58p[1] == T56{}, l58p[2] == nil)
l58m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l58m
out("1081.29", l58m)
func() {
defer func() { out("1081.31", recover()) }()
defer func() { func() { out("1081.32", recover()) }() }()
panic(int(9223372036854775807))
}()
type T59 struct {
A int
B [4]int8
C struct{ D, E int8 }
}
l60 := T59{A: int(f2i(float64(0.5))), B: ([4]int8{int8(127)})}
_ = l60
l61 := l60
_ = l61
l61.C.D, l61.C.E = 5, l61.C.D
out("1081.33", l60 == l61, l60, l61, fmt.Sprintf("%T %+v", l60, l61))
l60n := struct{ A int; B [][4]int8 }{id[int](int(9223372036854775807)) + int(3), [][4]int8{func() [4]int8 { if false { return ([4]int8{1: int8(0)}) }; return ([4]int8{int8(0x3), int8(1)}) }()}}
_ = l60n
out("1081.34", l60n)
l61p := [...]*T59{&l60, {}, nil}
_ = l61p
l61p[0].C.E = 9
out("1081.35", l60.C, *l61p[1] == T59{}, l61p[2] == nil)
l61m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l61m
out("1081.36", l61m)
for v62, v63 := range seq2[uint32](max(id[uint32](uint32(4294967295)), uint32(0)), uint32(len(a55.F0.F0)), uint32(2), id[uint32](uint32(3063247005)) >> 8) {
_, _ = v62, v63
defer out("1081.37", v62)
var v65 map[string]p1081_T1 = (map[string]p1081_T1{"zz": (p1081_T1{F0: a55.F0.F0}), "ab": a55.F0})
_ = v65
for range func(yield func() bool) { for n68 := 0; n68 < 4 && yield(); n68++ { } } {
f70 := func() float64 {
v71 := int(v62)
_ = v71
_ = v71
v63 = uint32(id[uint16](uint16(65)) / (id[uint16](uint16(10887)) | 1)) * ((uint32(0) ^ v63) - uint32(3) & v63)
a53 = (map[string][4]bool{})
return -float64(id[float64](float64(1e10)) + float64(-2.25))
}
v72 := f70()
_ = v72
_ = v72
out("1081.39", v72)
out("1081.46", tr("1081.40", 0) + tr("1081.41", 2)*tr("1081.42", 2), tr("1081.43", 0) - (tr("1081.44", 0) - tr("1081.45", 2)))
}
}
}

var p1081_G73 []uint64 = ([]uint64{id[uint64](uint64(0)) << (id[int](int(-73)) & 7), uint64(0b1)})

var p1081_G74 p1081_T3 = p1081_T3(p1081_T3(id[p1081_T3](p1081_T3(0)) * p1081_T3(1e10)) - p1081_T3(id[p1081_T3](p1081_T3(1)) + p1081_T3(1e10)))

func p1081_main() {
p1081_G73 = ([]uint64{(at(p1081_G73, tr("1081.47", id[uint](uint(18446744073709551614)))) >> (int32(id[uintptr](uintptr(0xfffffffffffffffe))) & 127)), max(id[uint64](uint64(0)), uint64(0o600466313127406202472), id[uint64](uint64(10867664623220649308)) * uint64(0)) * uint64(3), id[uint64](uint64(18446744073709551615)) % (id[uint64](uint64(12546738943842550454)) | 1) * (id[uint64](uint64(2)) - uint64(1))})
s75 := string([]byte(id[string]("")))
_ = s75
b76 := []byte(s75)
_ = b76
for i := range b76 { b76[i] ^= 226 }
out("1081.48", s75, string(b76), len([]rune(string(b76))), []rune(s75), string(b76) < s75)
for i, c := range string(b76) {
out("1081.49", i, c, string(c), string(b76)[i])
}
out("1081.50", p1081_G74, p1081_G73)
w78 := 0
_ = w78
for {
w78++
if w78 > 5 {
break
}
d80 := make(chan string, 4)
_ = d80
go func() {
defer close(d80)
defer func() { d80 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d80 <- "inner" }(); runtime.Goexit() }()
d80 <- "after"
}()
for x := range d80 { out("1081.51", x) }
try("1081.53", func() {
var x any = any(bool(!true))
out("1081.52", x.(p1081_T3))
})
for v81 := range 2 {
_ = v81
v83 := int(w78 * int(1<<(uint(id[int32](int32(0b0)))&7)))
_ = v83
_ = v83
}
}
type T84 struct {
A int64
B int32
C struct{ D, E int8 }
}
l85 := T84{A: id[int64](int64(9223372036854775807)) % (id[int64](int64(9223372036854775806)) | 1), B: id[int32](int32(68)) - int32(0o1)}
_ = l85
l86 := l85
_ = l86
l86.C.D, l86.C.E = 5, l86.C.D
out("1081.54", l85 == l86, l85, l86, fmt.Sprintf("%T %+v", l85, l86))
l85n := struct{ A int64; B []int32 }{id[int64](int64(-9223372036854775808)) - int64(1), []int32{int32(2147483646)}}
_ = l85n
out("1081.55", l85n)
l86p := [...]*T84{&l85, {}, nil}
_ = l86p
l86p[0].C.E = 9
out("1081.56", l85.C, *l86p[1] == T84{}, l86p[2] == nil)
l86m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l86m
out("1081.57", l86m)
x87 := int64(max(int64(len(id[string]("\U0001F600"))), int64(24)))
_ = x87
out("1081.58", x87, int(x87), uint8(int(x87)), uint(uint8(int(x87))))
out("1081.59", float32(x87), float64(x87), float32(float64(x87)))
x88 := float64(x87) / 3
_ = x88
out("1081.60", x88, float32(x88), float64(x88), int64(int16(f2i(float64(x88)))), uint8(f2i(float64(x88))))
out("1081.61", p1081_G73, p1081_G74)
p1081_G73 = ([]uint64)(nil)
x89 := uint(id[uint](uint(67)) | uint(86) ^ id[uint](uint(0x6e7c628467548a16)) >> (id[int64](int64(5180869126322367952)) & 7))
_ = x89
out("1081.62", x89, uint8(x89), int(uint8(x89)), int8(int(uint8(x89))))
out("1081.63", float32(x89), float64(x89), float32(float64(x89)))
x90 := float64(x89) / 3
_ = x90
out("1081.64", x90, float32(x90), float64(x90), int64(int32(f2i(float64(x90)))), uint8(f2i(float64(x90))))
f93 := func(a91 [3]int, a92 bool) bool {
p1081_G74 -= p1081_T3(p1081_G74 / p1081_T3(p1081_G74 * p1081_T3(1e-3)))
return a92
}
v94 := f93(([3]int{}), int64(1<<(id[uint](uint(0))&7)) == min(id[int64](int64(-9223372036854775808)), int64(-64)))
_ = v94
_ = v94
out("1081.65", v94)
v95 := f93(([3]int{int(id[uintptr](uintptr(1)))}), (!v94 && !v94))
_ = v95
_ = v95
out("1081.66", v95)
out("1081.67", v95, v94, p1081_G74, p1081_G73)
}

// program 1167
type p1167_T1 struct {
	F0 int16
}

func p1167_f2(a3 p1167_T1, a4 p1167_T1, a5 p1167_T1) p1167_T1 {
a3.F0 = ((func() int16 { if true { return a4.F0 }; return a3.F0 }() - a5.F0) * (a3.F0 * int16(-19420) ^ (a4.F0 + a3.F0)))
a5 = (p1167_T1{a3.F0})
return (p1167_T1{a3.F0})
}

func p1167_f6(a7 [1]string, a8 int, a9 string) p1167_T1 {
a8 = func() int { if (true && true || int(-5994748697932587152) <= a8) { return a8 & a8 }; return func() int { if (a8 <= a8) { return (a8 % (a8 | 1)) }; return int(a8) }() }()
a7[uint(a8)%1] += string([]byte(id[string]("\xed\xa0\x80")))
a7[uint(a8)%1] = string(cut(string(a7[uint(a8)%1])))
return (p1167_T1{F0: id[int16](int16(-22968)) << 15})
}

func p1167_f10(a11 map[[2]uint8]int, a12 p1167_T1)  {
s13 := id[string]("xyz\xed\xa0\x80é0")
_ = s13
b14 := []byte(s13)
_ = b14
for i := range b14 { b14[i] ^= 147 }
out("1167.1", s13, string(b14), len([]rune(string(b14))), []rune(s13), string(b14) < s13)
for i, c := range string(b14) {
out("1167.2", i, c, string(c), string(b14)[i])
}
b14 = append(b14, s13...)
out("1167.3", b14, copy(b14, "zz"), string(b14[:min(len(b14), 3)]))
type T16 struct {
A int
B p1167_T1
C struct{ D, E int8 }
}
l17 := T16{A: -id[int](int(-8708851399566325310)), B: (p1167_T1{F0: a12.F0})}
_ = l17
l18 := l17
_ = l18
l18.C.D, l18.C.E = 5, l18.C.D
out("1167.4", l17 == l18, l17, l18, fmt.Sprintf("%T %+v", l17, l18))
l17n := struct{ A int; B []p1167_T1 }{max(id[int](int(3)), int(1)), []p1167_T1{(p1167_T1{a12.F0})}}
_ = l17n
out("1167.5", l17n)
l18p := [...]*T16{&l17, {}, nil}
_ = l18p
l18p[0].C.E = 9
out("1167.6", l17.C, *l18p[1] == T16{}, l18p[2] == nil)
l18m := map[string][]struct{ X, Y int }{"a": {{1, 2}, {Y: 3}}, "b": nil}
_ = l18m
out("1167.7", l18m)
a19 := [2]uint{uint(3), uint(1<<(id[uint](uint(18446744073709551614))&7))}
_ = a19
a20, p21 := a19, &a19
_, _ = a20, p21
for i, x := range a19 {
a19[(i+1)%2] = x
}
out("1167.8", a19, a20, a19 == a20, *p21 == a19)
for i, x := range p21 {
p21[(i+1)%2] = x
}
out("1167.9", a19, len(p21))
func(x [2]uint) { x[0] = uint(18446744073709551615); out("1167.10", x) }(a19)
out("1167.11", a19)
g22 := [2][2]uint{a20, *p21}
_ = g22
g22[1][1], g22[0] = g22[0][1], g22[1]
out("1167.12", g22)
}

func p1167_g28[S ~[]E, E, R any](s S, f func(int, E) R, keep func(R) bool) (r []R, n int) {
	for i, e := range s {
		if x := f(i, e); keep == nil || keep(x) {
			r = append(r, x)
		} else {
			n++
		}
	}
	return
}

func p1167_f23(a24 string)  {
v25 := (p1167_T1{func() int16 { if true { return int16(0b101111) }; return int16(0) }() * (id[int16](int16(-37)) / 32767)})
_ = v25
_ = v25
for v26 := range 0 {
_ = v26
r29, n30 := p1167_g28([]bool{false, (false != false), !false}, func(i int, e bool) string { return "" }, func(q string) bool { return ((p1167_T1{v25.F0})) == (v25) && (any(uint64(uint64(1)))) == (any(bool(true))) })
_, _ = r29, n30
out("1167.13", r29, n30, len(r29))
}
f33 := func() (r31 uint16, e32 error) {
defer func() { if x := recover(); x != nil { e32 = fmt.Errorf("r %v", x) } }()
return min(uint16(1<<(id[uint](uint(2))&63)), id[uint16](uint16(65534)) << 8), nil
}
v34, v35 := f33()
_, _ = v34, v35
out("1167.14", v34, v35)
v25.F0 >>= id[uint8](uint8(254))
}

type p1167_N36 int64

type p1167_S37 struct {
	A p1167_N36
	b [4]int16
	C []p1167_N36
	D map[string]p1167_N36
	E any
	F *int
}

type p1167_I38 struct{ x int }

func (i p1167_I38) String() string { return fmt.Sprintf("<%d>", i.x) }

type p1167_R41 interface{ Read(n int) string }

type p1167_I44 interface {
	p1167_R41
	Close() error
}

type p1167_D42 struct {
	p1167_R41
	log []string
}

func (d *p1167_D42) Close() error {
	d.log = append(d.log, "close")
	return nil
}

type p1167_T43 string

func (t p1167_T43) Read(n int) string { return string(t[min(n, len(t)):]) }

func p1167_main() {
try("1167.16", func() {
x := [4]int{1, 2, 3, 4}
_ = x
p := &x
_ = p
i := (id[int](int(0))) % 6
_ = i
out("1167.15", p[i])
})
v39 := p1167_S37{p1167_N36(id[int64](int64(-80)) * int64(0b111111111111111111111111111111111111111111111111111111111111110)), ([4]int16{0: int16(1)}), []p1167_N36{1, 2}, map[string]p1167_N36{"k": 3}, p1167_I38{4}, nil}
_ = v39
fmt.Printf("%s %v\n", "1167.17", v39)
fmt.Printf("%s %T\n", "1167.18", v39)
fmt.Printf("%s %T %T %T %T\n", "1167.19", v39.A, v39.C, v39.D, v39.E)
fmt.Printf("%s %6.2f\n", "1167.20", 1.255)
fmt.Printf("%s %d\n", "1167.21", "s")
fmt.Printf("%s %08b\n", "1167.22", v39.A)
out("1167.29", tr("1167.23", false) && tr("1167.24", true) || tr("1167.25", true), tr("1167.26", false) || (tr("1167.27", true) && !tr("1167.28", false)))
switch (string(cut(fmt.Sprint(^id[int](int(2)))))) {
case "b":
case "ab", "":
d40 := make(chan string, 4)
_ = d40
go func() {
defer close(d40)
defer func() { d40 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d40 <- "inner" }(); runtime.Goexit() }()
d40 <- "after"
}()
for x := range d40 { out("1167.30", x) }
d45 := &p1167_D42{p1167_R41: p1167_T43("hello")}
_ = d45
var i46 p1167_I44 = d45
out("1167.31", i46.Read(2))
a47 := i46.Close()
_ = a47
out("1167.32", a47, d45.log)
x48, ok49 := p1167_R41(d45.p1167_R41).(p1167_I44)
_, _ = x48, ok49
out("1167.33", ok49, x48 == nil)
d45.p1167_R41 = nil
try("1167.34", func() { out("1167.35", i46.Read(0)) })
try("1167.36", func() { out("1167.37", any(d45).(fmt.Stringer) == nil) })
switch z := any(d45).(type) { case interface{ Foo() }: out("1167.38", "foo"); case p1167_I44, error: out("1167.39", z != nil); default: out("1167.40", "none") }
fallthrough
case "k1", "a":
}
f52 := func(a50 float32, a51 int64) int {
a50, a50 = a50, a50
try("1167.42", func() {
var p *struct{ a, b int }
if (any(int(int(0))).(int)) % 2 == 0 {
p = &struct{ a, b int }{1, 2}
}
out("1167.41", p.b)
})
return (func() int { if false { return int(0x3a) }; return int(0) }() & (id[int](int(9223372036854775807)) >> (id[int32](int32(4489787)) & 63)))
}
v53 := f52(-float32(id[uint8](uint8(254))), min(int64(id[uint](uint(0))), id[int64](int64(0)) - int64('!')))
_ = v53
_ = v53
out("1167.43", v53)
v54 := f52(float32(float32(id[float32](float32(-2.25)) - float32(1e10)) - float32(id[float64](float64(0)))), id[int64](int64(-9223372036854775808)) / 2 &^ (id[int64](int64(3)) >> 7))
_ = v54
_ = v54
out("1167.44", v54)
out("1167.45", v54, v53)
}

// program 1214
type p1214_T1 struct {
	F0 string
	F1 int
	F2 uint
}

type p1214_T2 float32

type p1214_T3 int16

func p1214_f4(a5 int64, a6 uint64) p1214_T3 {
var v7 p1214_T2 = [...]p1214_T2{p1214_T2(p1214_T2(id[float64](float64(-7.75))) - p1214_T2(id[p1214_T2](p1214_T2(1e10)) * p1214_T2(16777217))), p1214_T2(p1214_T2(-2.25) * p1214_T2(id[p1214_T2](p1214_T2(1e-3)) / id[p1214_T2](p1214_T2(1))))}[a6%2]
_ = v7
var v8 p1214_T3 = id[p1214_T3](p1214_T3(14)) << 63
_ = v8
return (p1214_T3(id[uint32](uint32(0))) << 15)
}

type p1214_S14 struct {
	G [2][2]int
	n string
}

func (s p1214_S14) Mut(i int) p1214_S14 {
	s.G[i%2][0]++
	s.n += "m"
	return s
}

func p1214_f9() (r10 any, r11 int32) {
for r11 = range int32(0) {
try("1214.1", func() {
var e error
_ = e.Error()
})
}
a15 := p1214_S14{G: [2][2]int{{1, 2}, {int(r11), 4}}}
_ = a15
b16 := a15
_ = b16
p18 := &b16.G[1]
_ = p18
p18[0]--
c17 := b16.Mut(2)
_ = c17
out("1214.2", a15, b16, c17, a15 == b16, a15.G == c17.G, a15.G[0] == b16.G[0])
a15.G[0], a15.G[1] = a15.G[1], a15.G[0]
a15c := make(chan p1214_S14, 1)
_ = a15c
a15c <- a15
a15.G[1][1] = 9
out("1214.3", (<-a15c).G)
out("1214.4", a15)
b16s := [...]p1214_S14{{n: "x"}, 2: {n: "y"}}
_ = b16s
for _, e := range b16s { e.n += "z"; e.G[0][0] = 7 }
for i := range b16s { b16s[i].G[1][1] += int(i) }
out("1214.5", b16s, len(b16s))
return any(float64(float64(id[float64](float64(-2.25)) * float64(16777217)))), tr("1214.6", int32(len(id[string]("\u00e9\u00e9\u00e9bc"))))
}

var p1214_G19 map[bool]int = (map[bool]int{})

var p1214_G20 uint32 = id[uint32](uint32(2551051840)) << id[uint](uint(3)) ^ (id[uint32](uint32(3)) - uint32(1))

var p1214_G21 []int8 = ([]int8)(nil)

type p1214_R22 interface{ Read(n int) string }

type p1214_I25 interface {
	p1214_R22
	Close() error
}

type p1214_D23 struct {
	p1214_R22
	log []string
}

func (d *p1214_D23) Close() error {
	d.log = append(d.log, "close")
	return nil
}

type p1214_T24 string

func (t p1214_T24) Read(n int) string { return string(t[min(n, len(t)):]) }

type p1214_S40 struct {
	G [2][2]int
	n string
}

func (s p1214_S40) Mut(i int) p1214_S40 {
	s.G[i%2][0]++
	s.n += "m"
	return s
}

type p1214_A45 struct {
	X uint
	Y uint8
}

func (a p1214_A45) Get(x uint) uint {
	return x % (a.X | 1)
}

func (a *p1214_A45) Set(x uint) {
	a.X, a.Y = x &^ (x >> 64), a.Y &^ a.Y
}

func (a p1214_A45) Name() string { return fmt.Sprint("A", a.X) }

type p1214_B46 struct {
	p1214_A45
	Z int
}

type p1214_C47 struct {
	N string
	*p1214_B46
	X int8
}

type p1214_I48 interface {
	Get(uint) uint
	Name() string
}

func p1214_main() {
d26 := &p1214_D23{p1214_R22: p1214_T24("hello")}
_ = d26
var i27 p1214_I25 = d26
out("1214.7", i27.Read(3))
a28 := i27.Close()
_ = a28
out("1214.8", a28, d26.log)
x29, ok30 := p1214_R22(d26).(p1214_I25)
_, _ = x29, ok30
out("1214.9", ok30, x29 == nil)
d26.p1214_R22 = nil
try("1214.10", func() { out("1214.11", i27.Read(0)) })
try("1214.12", func() { out("1214.13", any(d26).(fmt.Stringer) == nil) })
switch z := any(d26).(type) { case interface{ Foo() }: out("1214.14", "foo"); case p1214_I25, error: out("1214.15", z != nil); default: out("1214.16", "none") }
a31, b32 := complex128(complex(1, -5)), complex(float64(2), 0)
_, _ = a31, b32
c33 := a31*b32
_ = c33
out("1214.17", c33, a31+b32, a31-b32*2i, -a31, a31 == b32, real(c33), imag(c33) + 1, c33 / 2, a31 / (0+4i))
c33 *= a31
c33++
out("1214.18", c33, any(c33) == any(a31), map[complex128]int{a31: 1}[a31])
out("1214.19", p1214_G21, p1214_G20)
x34 := int16(id[int16](int16(32767)) >> 64 ^ id[int16](int16(2)) % (-32768))
_ = x34
out("1214.20", x34, int8(x34), uintptr(int8(x34)), uint64(uintptr(int8(x34))))
out("1214.21", float32(x34), float64(x34), float32(float64(x34)))
x35 := float32(x34) / 3
_ = x35
out("1214.22", x35, float32(x35), float64(x35), int64(int8(f2i(float64(x35)))), uint8(f2i(float64(x35))))
switch x36 := any(([]p1214_T1)(([]p1214_T1{(p1214_T1{"\xc3", int(2), uint(0)}), (p1214_T1{" \u00e9é", int(0), uint(0x0)}), (p1214_T1{"0\x00", int(0), uint(3)})}))).(type) {
case []p1214_T1:
_ = x36
out("1214.23", x36)
case p1214_T3:
_ = x36
out("1214.24", x36)
case p1214_T1:
_ = x36
out("1214.25", x36)
case nil:
out("1214.26", x36)
default:
out("1214.27", fmt.Sprintf("%T", x36))
}
a37 := byFloat32{{float32(id[float32](float32(-7.75)) * float32(0.1)), 0}, {float32(id[float32](float32(1.0000001)) / id[float32](float32(0))), 1}, {-id[float32](float32(1)), 2}, {float32(3), 3}, {float32(id[float32](float32(1e-3)) - float32(3)), 4}, {float32(id[float32](float32(0)) * float32(16777217)), 5}}
_ = a37
sort.Stable(a37)
out("1214.28", a37)
out("1214.29", sort.Search(24, func(i int) bool { return i*i >= 24 }))
out("1214.30", p1214_G21, p1214_G20)
p1214_G19 = p1214_G19
w38 := make(chan chan int)
_ = w38
go func() { for c := range w38 { v := <-c; c <- v * v } }()
for i := range 6 {
c := make(chan int)
_ = c
w38 <- c
c <- i
out("1214.31", i, <-c)
}
close(w38)
a41 := p1214_S40{G: [2][2]int{{1, 2}, {int(1), 4}}}
_ = a41
b42 := a41
_ = b42
p44 := &b42.G[1]
_ = p44
p44[0]--
c43 := b42.Mut(0)
_ = c43
out("1214.32", a41, b42, c43, a41 == b42, a41.G == c43.G, a41.G[0] == b42.G[0])
a41.G[0], a41.G[1] = a41.G[1], a41.G[0]
a41c := make(chan p1214_S40, 1)
_ = a41c
a41c <- a41
a41.G[1][1] = 9
out("1214.33", (<-a41c).G)
out("1214.34", a41)
b42s := [...]p1214_S40{{n: "x"}, 2: {n: "y"}}
_ = b42s
for _, e := range b42s { e.n += "z"; e.G[0][0] = 7 }
for i := range b42s { b42s[i].G[1][1] += int(i) }
out("1214.35", b42s, len(b42s))
out("1214.36", p1214_G21, p1214_G20)
c49 := p1214_C47{"n", &p1214_B46{p1214_A45{uint(id[uintptr](uintptr(1))), uint8(id[uint64](uint64(0)))}, 5}, 3}
_ = c49
g50 := c49.Get
_ = g50
h51 := c49.Set
_ = h51
c49.Set(id[uint](uint('!')) + uint(7680306764771184983))
out("1214.37", c49.p1214_A45.X, c49.X, c49.Y, c49.Z, c49.Name())
out("1214.38", g50(^id[uint](uint(1))))
h51(uint(18446744073709551615))
out("1214.39", c49.p1214_A45.X, c49.Get(1))
var i52 p1214_I48 = &c49
g50i := i52.Get
_ = g50i
c49.Set(id[uint](uint(0o1777777777777777777777)) + uint(3))
out("1214.40", i52.Name(), i52.Get(2), g50i(2))
d53 := c49
_ = d53
d53.Y = min(id[uint8](uint8(1)), uint8(229))
d53.Z++
out("1214.41", c49.Y, d53.Y, c49.Z, d53.Z)
out("1214.42", p1214_A45.Get(p1214_A45{id[uint](uint(0o2)) % 16, -id[uint8](uint8(3))}, 3), (*p1214_A45).Name(&c49.p1214_A45), p1214_C47.Name(c49))
out("1214.43", p1214_G20, p1214_G21)
}

// program 1216
type p1216_T1 struct {
	F0 int
	F1 uintptr
}

type p1216_T2 struct {
	F0 uint8
	F1 float32
}

type p1216_T3 struct {
	F0 p1216_T1
	F1 int16
}

type p1216_T4 struct {
	F0 []p1216_T3
	F1 [2]string
}

func p1216_f5() float64 {
for v6, v7 := range string(cut(fmt.Sprint(int(id[uint8](uint8(1)))))) {
_, _ = v6, v7
for v9 := range int(1) {
_ = v9
v9--
v6 = int(len(id[string](""))) >> 15 ^ (int(1<<(id[uint](uint(2440016130220730411))&7)) ^ (int(30) | v6))
for v11 := range int(5) {
_ = v11
v11 = v6
v6 <<= uint8((id[uint](uint(18446744073709551615)) % 5))
v13 := (p1216_T3{(p1216_T1{v9, uintptr(3)}), int16(-91)})
_ = v13
_ = v13
}
}
v7 ^= v7 &^ int32(id[uint64](uint64(18446744073709551614)))
}
g14 := 0
_ = g14
L15:
g14++
{
}
if g14 < 2 {
goto L15
}
return float64(float64((id[float64](float64(0.1)) + float64(1e-3))) + float64(id[uint](uint(1))))
}

func p1216_f16(a17 p1216_T1, a18 p1216_T1, a19 uint) (r20 p1216_T3) {
v21 := false
_ = v21
_ = v21
if v21 {
a17.F0 ^= r20.F0.F0
}
if ((func() p1216_T2 { if v21 { return (p1216_T2{uint8(225), float32(-7.75)}) }; return (p1216_T2{uint8(255), float32(1)}) }()) != (func() p1216_T2 { if v21 { return (p1216_T2{uint8(254), float32(0.5)}) }; return (p1216_T2{F0: uint8(3), F1: float32(1)}) }())) {
for v22, v23 := range string([]rune(string(rune(id[int32](int32(0)))))) {
_, _ = v22, v23
}
}
return (p1216_T3{F0: (p1216_T1{int(0), r20.F0.F1})})
}

func p1216_f25(a26 p1216_T1, a27 int) uint64 {
a27 = (a27 & int((id[uint8](uint8(3)) & uint8(1))))
a26.F0 = a27 * (a26.F0 >> (id[uint](uint(1)) & 71) ^ a26.F0)
a26.F0 = a26.F0 &^ -(a26.F0 >> 1)
a26.F1 = a26.F1
a27 = a27
return uint64(a26.F0)
}

func p1216_f28(a29 any, a30 uint16) uint {
a30 |= a30
a30 = a30
return uint(id[uint8](uint8(254)) + uint8(255))
}

var p1216_G31 p1216_T1 = (p1216_T1{int(len(id[string]("\xff\xc3\xed\xa0\x80"))), uintptr(1<<(id[uint](uint(2))&7))})

var p1216_G32 bool = ((false || false) == (false && true))

func p1216_va56(k int, xs ...p1216_T3) (int, bool, []p1216_T3) {
	if len(xs) > 0 && k > 0 {
		xs[0] = xs[len(xs)-1]
	}
	return len(xs), xs == nil, xs
}

type p1216_E69 struct{ code int }

func (e *p1216_E69) Error() string { return fmt.Sprint("e", e.code) }

type p1216_E70 struct {
	w error
	n string
}

func (e p1216_E70) Error() string { return e.n + ": " + e.w.Error() }

func (e p1216_E70) Unwrap() error { return e.w }

func p1216_main() {
p1216_G31.F0 &^= p1216_G31.F0
out("1216.1", p1216_G31, p1216_G32)
m33 := map[float64]int{}
_ = m33
n34 := float64(math.NaN())
_ = n34
m33[n34] = 1
m33[n34] = 2
m33[0] = int(len(id[string]("\xed\xa0\x80\u00e9\U0001F600\xc3")))
m33[float64(math.Copysign(0, -1))]++
delete(m33, n34)
n35 := 0
_ = n35
for k, v := range m33 {
if k != k {
n35 += v
}
}
_, o36 := m33[n34]
_, _ = 0, o36
out("1216.2", len(m33), n35, o36, m33[0])
a37 := [2]float64{n34, 1}
_ = a37
out("1216.3", a37 == a37, any(a37) == any(a37), min(n34, 1), max(1, n34))
out("1216.4", p1216_G31, p1216_G32)
v38 := uint32(uint32(1<<(id[uint](uint(18446744073709551615))&63)) * tr("1216.5", id[uint32](uint32(0b11111111111111111111111111111110))))
_ = v38
p39 := &v38
_ = p39
p40 := &p39
_ = p40
**p40 = v38 - v38
out("1216.6", v38, *p39)
*p40 = new(uint32)
out("1216.7", p39 == &v38, *p39, *p39 == v38)
*p39, *p40 = v38 | v38, &v38
out("1216.8", *p39, p39 == *p40)
out("1216.9", p1216_G31, v38, p1216_G32)
v41 := any(any(uint16(any(uint16((id[uint16](uint16(0)) % 9))).(uint16))))
_ = v41
_ = v41
out("1216.10", p1216_G31, p1216_G32, v41)
for v42, v43 := range seq2[p1216_T3]() {
_, _ = v42, v43
for v45, v46 := range seq2[bool](true) {
_, _ = v45, v46
for v48 := range seq("1216.11", 0) {
_ = v48
v38 = ((v38 ^ uint32(0)) % (v38 | 1)) & max(v38 >> 15, id[uint32](uint32(0o0)) % (id[uint32](uint32(265309059)) | 1))
v51 := p1216_f28(any(nil), id[uint16](uint16(73)) / 1 * (id[uint16](uint16(79)) + uint16(65535)))
_ = v51
_ = v51
out("1216.12", v51)
try("1216.14", func() {
x := []int{1, 2}[:(int(int64(id[uint8](uint8(0)))))&1+1]
_ = x
out("1216.13", [2]int(x))
})
}
a52 := [2]float32{float32(id[float32](float32(-1e30)) - float32(-2.25)), float32(id[float32](float32(-7.75)) * float32(16777217))}
_ = a52
a53, p54 := a52, &a52
_, _ = a53, p54
for i, x := range a52 {
a52[(i+1)%2] = x
}
out("1216.15", a52, a53, a52 == a53, *p54 == a52)
for i, x := range p54 {
p54[(i+1)%2] = x
}
out("1216.16", a52, len(p54))
func(x [2]float32) { x[0] = [...]float32{float32(0x1.8p1), float32(1e10)}[v38%2]; out("1216.17", x) }(a52)
out("1216.18", a52)
g55 := [2][2]float32{a53, *p54}
_ = g55
g55[1][0], g55[0] = g55[0][1], g55[1]
out("1216.19", g55)
s57 := []p1216_T3{(p1216_T3{F1: v43.F1}), (p1216_T3{p1216_G31, v43.F1})}
_ = s57
a58, b59, c60 := p1216_va56(1, s57...)
_, _, _ = a58, b59, c60
out("1216.20", a58, b59, c60, s57)
a58, b59, _ = p1216_va56(1)
out("1216.21", a58, b59)
a58, b59, c60 = p1216_va56(0, any(p1216_T3(v43)).(p1216_T3))
out("1216.22", a58, b59, c60)
out(fmt.Sprint(p1216_va56(1, nil...)))
}
v42 = v43.F0.F0 << id[uint16](uint16(10677)) * tr("1216.23", v42) &^ (int(3) & v42 + int(id[uint16](uint16(0xdc1d))))
for range func(yield func() bool) { for n63 := 0; n63 < 4 && yield(); n63++ { } } {
for v65, v66 := range seq2[float64]() {
_, _ = v65, v66
v43.F0.F0 = int(1<<((id[uint](uint(18446744073709551614)) - uint(3))&63)) * (int(id[uint64](uint64(3))) & int(id[uint16](uint16(0))))
}
}
}
out("1216.24", v41, v38, p1216_G31)
v68 := p1216_f28(any(int64(any(int64(int64(-4354697128106918755))).(int64))), uint16(1<<(uint(id[uint](uint(18446744073709551615)))&63)))
_ = v68
_ = v68
out("1216.25", v68)
out("1216.26", v68, p1216_G32, v38)
p1216_G32 = !p1216_G32
p1216_G31.F1 %= p1216_G31.F1 | 1
v68 = uint(1<<(v68&7))
e71 := error(&p1216_E69{0})
_ = e71
e72 := error(p1216_E70{e71, "w"})
_ = e72
e73 := fmt.Errorf("f %w", e72)
_ = e73
var e74 *p1216_E69
var e75 p1216_E70
out("1216.27", errors.Is(e73, e71), errors.Is(e71, e73), e71 == e71, errors.Is(e73, &p1216_E69{1}))
ok76 := errors.As(e73, &e74)
_ = ok76
ok77 := errors.As(e73, &e75)
_ = ok77
out("1216.28", ok76, ok77, e74.code, e75.n, e73.Error(), errors.Unwrap(e72) == e71)
try("1216.29", func() { panic(e71) })
try("1216.30", func() { var e *p1216_E69; var x error = e; out("1216.31", x == nil, e == nil); _ = x.Error() })
out("1216.32", p1216_G31, v38, v68)
out("1216.33", v68, v41, p1216_G32, v38, p1216_G31)
}

// program 1256
type p1256_T1 struct {
	F0 any
	F1 [3]uint8
	F2 [2]bool
	F3 map[int]int
}

func p1256_f2() (r3 uint64) {
r3, r3 = r3, r3
for range 1 {
v6 := int8((int8(1<<(id[uint](uint(0o1777777777777777777777))&63)) << (int64(1<<(id[uint](uint(18446744073709551615))&63)) & 63) % (any(int8(min(id[int8](int8(-128)), int8(0b1)))).(int8) | 1)))
_ = v6
_ = v6
}
return r3
}

func p1256_f7(a8 int64) (r9 float32) {
a8 = a8
a8, r9 = (int64(id[uint64](uint64(0))) / 3), r9
return float32((id[int32](int32(2147483647)) / 3))
}

func p1256_f10() uint32 {
return func() uint32 { if false { return uint32(id[uint32](uint32(3))) }; return uint32(len(id[string]("bc\xff\U0001F600\xe4\xb8"))) }()
}

func p1256_f11() (r12 int8, r13 int) {
a14 := []uint32{uint32(r12), id[uint32](uint32(1)) & uint32(1), id[uint32](uint32(2342946195)) * uint32(0), id[uint32](uint32(0x1)) * uint32(3)}
_ = a14
b15 := [3]uint32{1, 2, 3}
_ = b15
for i, x := range a14 {
a14[(i+1)%len(a14)]++
out("1256.1", i, x)
}
out("1256.2", a14)
for i, x := range &b15 {
b15[2-i] += x
out("1256.3", i, x)
}
out("1256.4", b15)
var i16 struct { k int; v [2]uint32 }
for i16.k, i16.v[i16.k%2] = range b15 {
if i16.k == 2 { break }
}
out("1256.5", i16)
g17 := 0
_ = g17
L18:
g17++
{
func() {
defer func() { out("1256.6", recover()) }()
defer recover()
defer panic(r13)
}()
f19 := func() int64 {
r13, r13 = r13 & int(id[int32](int32(-34))), r13
return int64(0o77)
}
v20 := f19()
_ = v20
_ = v20
out("1256.7", v20)
v20, v20 = v20, v20
}
if g17 < 1 {
goto L18
}
for v21, v22 := range string([]byte(id[string]("\xe4\xb8é\xff\u00e9"))) {
out("1256.8", v21, v22)
r12++
switch (((v22 | v22) << (func() int64 { if false { return int64(2) }; return int64(9223372036854775807) }() & 63) & 3)) {
case 1:
s24 := id[string]("\xe4\xb8xyz")
_ = s24
b25 := []byte(s24)
_ = b25
for i := range b25 { b25[i] ^= 9 }
out("1256.9", s24, string(b25), len([]rune(string(b25))), []rune(s24), string(b25) < s24)
for i, c := range string(b25) {
out("1256.10", i, c, string(c), string(b25)[i])
}
var sb26 strings.Builder
for i := 3; i > 0; i-- { fmt.Fprintf(&sb26, "%d,", i) }
out("1256.11", sb26.String())
case 0, 2:
case 3:
}
}
return
}

var p1256_G27 []int8 = ([]int8{int8(1<<(id[uint](uint(2))&7)), id[int8](int8(126)) >> 32, int8(f2i(float64(1.0000001))), min(id[int8](int8(127)), int8(0x7f))})

var p1256_G28 bool = !(false || true)

type p1256_O38 struct {
	f  func(int) int
	gs [2]func() p1256_O38
	n  int
}

func (o *p1256_O38) Add(k int) int {
	o.n += k
	return o.n
}

func p1256_main() {
try("1256.12", func() {
defer func() { panic(fmt.Sprint(id[int](int(3)) >> 3 >> 0, recover())) }()
panic(1)
})
const k29 = (453274006600 | ((len("") * 2147483647) * (255 & len(""))))
out("1256.13", uint(k29), int(k29))
const (
K30 = 6 - iota
_
K31
K32
)
out("1256.14", K30, K31, K32, fmt.Sprintf("%T", K31))
const v33 uint32 = 730100050
_ = v33
out("1256.15", v33 / 3, v33 % 7, v33 >> 2, v33 &^ 5)
x34 := (id[int32](int32(2147483646)) + int32(3) - int32(-52))
_ = x34
switch y35 := x34 & 7; {
case y35 < 2, y35 == 5:
out("1256.16", "a", y35)
case y35 == 3:
y35 := "in"
_ = y35
out("1256.17", y35)
fallthrough
default:
out("1256.18", "d", y35)
}
if y35 := x34 % 3; y35 == 0 {
out("1256.19", y35)
} else if y35b := y35 + 1; y35b > 1 {
out("1256.20", y35, y35b)
} else {
out("1256.21", y35b, y35)
}
switch y35, k := x34, any(x34); v := k.(type) {
case string, nil:
out("1256.22", v, y35)
case int32:
out("1256.23", v+1 == y35+1)
}
p1256_G27 = ([]int8{-(id[int8](int8(1)) << (id[int](int(2)) & 7))})
try("1256.25", func() {
y := any(int64(int64(9223372036854775807))).(int64) & 1
_ = y
out("1256.24", (id[int64](int64(0x7fffffffffffffff)) ^ int64(-5837292093530216209)) % y)
})
v36, v37 := p1256_f11()
_, _ = v36, v37
_, _ = v36, v37
out("1256.26", v36, v37)
switch ((min(uint8(id[int32](int32(2))), id[uint8](uint8(0)) % 100) & 3)) {
case 0:
default:
o39 := p1256_O38{n: 0}
_ = o39
o39.f = o39.Add
o39.gs[1] = func() p1256_O38 { o39.n *= 2; return o39 }
h40 := o39.gs[1]()
_ = h40
out("1256.27", h40.n, h40.gs[0] == nil)
out("1256.28", h40.f(7))
out("1256.29", o39.n, h40.n)
m41 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m41
k42 := []string{"p", "q"}
_ = k42
k42f := m41["j"](k42...)
_ = k42f
out("1256.30", k42f())
out("1256.31", k42, m41["j"]("z")())
func(f func() int) { defer func() { out("1256.32", f()) }(); out("1256.33", f()) }(func() int { return o39.Add(1) })
v43, v44 := p1256_f11()
_, _ = v43, v44
_, _ = v43, v44
out("1256.34", v43, v44)
}
x45 := []int{1, 2, 3}
_ = x45
ix45 := 0
_ = ix45
ix45, x45[ix45] = 1, 9
x45[0], x45[1], x45[2] = x45[2], x45[0], x45[1]
out("1256.35", x45, ix45)
out("1256.36", v37, p1256_G27, v36)
func() {
defer func() { out("1256.37", recover()) }()
func() {
defer func() { x := recover(); out("1256.38", x); panic(fmt.Sprint(x, "!")) }()
panic(v37)
}()
}()
f48 := func(a46 [2]int64, a47 [1]int) uint {
v49, v50 := p1256_f11()
_, _ = v49, v50
_, _ = v49, v50
out("1256.39", v49, v50)
return [...]uint{tr("1256.40", id[uint](uint(18446744073709551615))), id[uint](uint(2914928142805946466)) >> id[uint](uint(1))}[uint(v50)%2]
}
v51 := f48(([2]int64{1: int64(id[int16](int16(1)))}), ([1]int{}))
_ = v51
_ = v51
out("1256.41", v51)
c52 := make(chan int, 2)
_ = c52
c52 <- v37 | v37
c52 <- int(len(id[string]("\xe4\xb8\U0001F600\x000")))
out("1256.42", len(c52), <-c52, <-c52)
var d53 <-chan int = c52
close(c52)
_, okd53 := <-d53
_, _ = 0, okd53
out("1256.43", okd53)
out("1256.44", v51, p1256_G27, v37, v36, p1256_G28)
}

// program 1321
type p1321_T1 struct {
	F0 any
}

func p1321_f2(a3 [1]uint32) uint32 {
a3, a3 = a3, a3
v4 := int(min(max(id[int](int(2)), int(-7527652795596833700), id[int](int('D')) * int(0b1)) ^ (id[int](int(-8244810147858925669)) << 15), id[int](int(3)) + int(8621502653358154868) + [...]int{int(-9223372036854775808), int(2), int(-31)}[0]))
_ = v4
_ = v4
return a3[uint(v4)%1]
}

type p1321_P10[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p1321_P10[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p1321_P10[K, V]) Swap(f func(V) K, g func(K) V) p1321_P10[K, V] { return p1321_P10[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p1321_P10[_, V]) Val() V { return p.v }

type p1321_L11[T any] struct {
	next *p1321_L11[T]
	val  T
}

func (l *p1321_L11[T]) Push(x T) *p1321_L11[T] { return &p1321_L11[T]{l, x} }

func (l *p1321_L11[T]) All() func(func(int, T) bool) {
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

func p1321_f5(a6 uintptr, a7 [1]int16) [1]bool {
w8 := make(chan chan int)
_ = w8
go func() { for c := range w8 { v := <-c; c <- v * v } }()
for i := range 4 {
c := make(chan int)
_ = c
w8 <- c
c <- i
out("1321.1", i, <-c)
}
close(w8)
if id[int](int(0)) <= int(3) && (false || false) {
var p12 p1321_P10[[2]string, int64]
out("1321.2", p12.Put(([2]string{1: "\t\xed\xa0\x80"}), int64('"')), p12.Put(([2]string{"\n", "é \xff"}), id[int64](int64(9223372036854775807)) + int64(3)))
out("1321.3", p12, p12.Val(), strings.Contains(fmt.Sprintf("%T", p12), "["))
out("1321.4", p12.Swap(func(a int64) [2]string { return ([2]string{string(rune(19990)), string(func(s14 string, n uint) string { return s14[n%uint(len(s14)+1):] }("\u00e9", id[uint](uint(2))))}) }, func(a [2]string) int64 { return id[int64](int64(8038276090536542947)) >> (id[int32](int32(1)) & 7) * int64(f2i(float64(16777217))) }))
var l13 *p1321_L11[int64]
l13 = l13.Push(tr("1321.5", id[int64](int64(1))))
l13 = l13.Push(id[int64](int64(9223372036854775806)) &^ int64(-9223372036854775808))
l13 = l13.Push(int64(0o777777777777777777776))
for v15, v16 := range l13.All() {
out("1321.6", v15, v16)
f20 := func() (r18 float64, e19 error) {
defer func() { if x := recover(); x != nil { e19 = fmt.Errorf("r %v", x) } }()
defer out("1321.7", r18)
r18 = r18
return r18, nil
}
v21, v22 := f20()
_, _ = v21, v22
out("1321.8", v21, v22)
}
p12q := p1321_P10[[2]string, p1321_P10[int, string]]{}
_ = p12q
p12q.v.Put(4, "")
out("1321.9", p12q.v.v, p12q.v.n, p12q)
var v23 map[int64][3]bool = (map[int64][3]bool{})
_ = v23
a24, b25 := complex64(complex(0, -8)), complex(float32(-5), -4)
_, _ = a24, b25
c26 := a24*b25
_ = c26
out("1321.10", c26, a24+b25, a24-b25*2i, -a24, a24 == b25, real(c26), imag(c26) + 1, c26 / 2, a24 / (0+4i))
c26 *= a24
c26++
out("1321.11", c26, any(c26) == any(a24), map[complex64]int{a24: 1}[a24])
}
return ([1]bool{})
}

var p1321_G27 [3]int16 = ([3]int16{(id[int16](int16(-32768)) - int16(-1))})

var p1321_G28 float64 = float64(func() float64 { if true { return float64(0.5) }; return float64(-7.75) }() * float64(id[float64](float64(3)) * float64(0x1.8p1)))

type p1321_P30[K comparable, V any] struct {
	k K
	v V
	n int
}

func (p *p1321_P30[K, V]) Put(k K, v V) bool {
	if p.k == k {
		p.v = v
		return false
	}
	p.k, p.v = k, v
	p.n++
	return true
}

func (p p1321_P30[K, V]) Swap(f func(V) K, g func(K) V) p1321_P30[K, V] { return p1321_P30[K, V]{f(p.v), g(p.k), p.n + 1} }

func (p p1321_P30[_, V]) Val() V { return p.v }

type p1321_L31[T any] struct {
	next *p1321_L31[T]
	val  T
}

func (l *p1321_L31[T]) Push(x T) *p1321_L31[T] { return &p1321_L31[T]{l, x} }

func (l *p1321_L31[T]) All() func(func(int, T) bool) {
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

type p1321_B42 []byte

func (b *p1321_B42) Write(p []byte) (int, error) {
	*b = append(*b, p...)
	return len(p), nil
}

func p1321_main() {
const k29 = 2.0
out("1321.12", uint16(k29), uint16(2.0), int(k29), int(2.0), int32(k29), uint32(k29), uint32(2.0), float32(k29), float64(k29), complex128(complex(k29, 1)), complex64(k29 + 2i), k29 >= ((4611686018427387904 >> 52) + (0 - 7)))
var p32 p1321_P30[uintptr, [1]int]
out("1321.13", p32.Put(func() uintptr { if true { return uintptr('d') }; return uintptr(0) }(), ([1]int{})), p32.Put(id[uintptr](uintptr(99)) - uintptr(18446744073709551614), ([1]int{int(0o100647245645561606235)})))
out("1321.14", p32, p32.Val(), strings.Contains(fmt.Sprintf("%T", p32), "["))
out("1321.15", p32.Swap(func(a [1]int) uintptr { return uintptr(2) }, func(a uintptr) [1]int { return ([1]int{}) }))
var l33 *p1321_L31[[1]int]
l33 = l33.Push(([1]int{}))
l33 = l33.Push(([1]int{int(0)}))
for v34, v35 := range l33.All() {
out("1321.16", v34, v35)
v37 := ([2]int)(any(([2]int)(([2]int{}))).([2]int))
_ = v37
p38 := &v37
_ = p38
p39 := &p38
_ = p39
**p39 = ([2]int{})
out("1321.17", v37, *p38)
*p39 = new([2]int)
out("1321.18", p38 == &v37, *p38, *p38 == v37)
*p38, *p39 = ([2]int{int(1), v35[0]}), &v37
out("1321.19", *p38, p38 == *p39)
p39f := &p38[0]
_ = p39f
*p39f = v34
out("1321.20", v37)
}
p32q := p1321_P30[uintptr, p1321_P30[int, string]]{}
_ = p32q
p32q.v.Put(4, string(cut(string(id[string]("\U0001F600") + "\xe4\xb8\né"))))
out("1321.21", p32q.v.v, p32q.v.n, p32q)
w40 := make(chan int, 9)
_ = w40
x41 := make(chan [2]int)
_ = x41
for range 3 { go func() { s, k := 0, 0; for v := range w40 { s += v; k++ }; x41 <- [2]int{s, k} }() }
for i := range 27 { w40 <- i }
close(w40)
x41r := [3][2]int{<-x41, <-x41, <-x41}
_ = x41r
out("1321.22", x41r[0][0]+x41r[1][0]+x41r[2][0], x41r[0][1]+x41r[1][1]+x41r[2][1])
a43 := id("bc xyz")
_ = a43
b44 := []byte(a43)
_ = b44
for i := range b44 { b44[i] ^= 0x20 }
out("1321.23", a43, string(b44), len([]rune(a43)), string([]rune(a43)) == a43)
var c45 p1321_B42
fmt.Fprintf(&c45, "%v,%q", -7, a43)
fmt.Fprint(&c45, "\xff\xe4\xb80\xc3")
out("1321.24", string(c45), strings.ToUpper(string(c45[:2])))
out("1321.25", strings.Map(func(r rune) rune { if r == 'a' || r > 0x7f { return -1 }; return r + 1 }, a43), strings.FieldsFunc("", func(r rune) bool { return r == 'b' || r == ' ' }), strings.Compare(a43, "\xed\xa0\x80\u00e9世"))
out("1321.26", p1321_G28, p1321_G27)
p1321_G27 = ([3]int16{})
out("1321.27", p1321_G27, p1321_G28)
}

// program 1396
type p1396_T1 struct {
	F0 [4]uintptr
	F1 [4]uint16
}

type p1396_T2 uintptr

func p1396_f3(a4 string, a5 uint8) p1396_T2 {
switch {
case ((id[uint](uint(3)) - uint(3)) >= uint(18446744073709551615)):
case id[int](int(2)) * int(0x1) == id[int](int(3)) << (id[int](int(-29)) & 63):
a4 = string(rune(55296))
case id[uint](uint(0)) / 10 != id[uint](uint(0)) * uint(2):
}
var v6 [3]p1396_T1 = ([3]p1396_T1{(p1396_T1{}), (p1396_T1{([4]uintptr{0: uintptr(18446744073709551615)}), ([4]uint16{2: uint16(1)})})})
_ = v6
var v7 [4]uint8 = ([4]uint8{1: uint8(0) - a5})
_ = v7
return p1396_T2(id[int16](int16(48)))
}

func p1396_f8() (r9 bool) {
return r9
}

func p1396_f10() (r11 int) {
var v12 p1396_T1 = (p1396_T1{([4]uintptr{}), ([4]uint16{uint16(3), uint16(1<<(id[uint](uint(18446744073709551614))&7))})})
_ = v12
v12.F0[uint(r11)%4] -= uintptr((id[int16](int16(0x3de7)) &^ int16(2)))
return max(int(id[int64](int64(2))), r11, func() int { if false { return r11 }; return r11 }())
}

func p1396_f13(a14 p1396_T2) (string, uint16) {
try("1396.2", func() {
var m map[string]int
out("1396.1", m["a"], len(m))
m["a"] = id[int](int(9223372036854775806)) * int(-7950391944910228016) &^ p1396_f10()
})
if v15 := int(max(id[int](int(2)) ^ int(0b110100111011111010110110001011111111110101010011101001011010100), id[int](int(0)) / (id[int](int(1)) | 1))); v15 == v15 && (!false && (([3]bool{true})) != (([3]bool{0: true}))) {
v15 = p1396_f10() + v15
var w16 sync.Once
x17 := 0
_ = x17
for range 7 { w16.Do(func() { x17++; out("1396.3", "once") }) }
out("1396.4", x17)
v15 &= v15
} else if ((any(float32(float32(16777217)))) != (any(([3]uint)(([3]uint{uint(1), uint(7099433857301195314), uint(1)}))))) {
var fs18 []func() int
for i19 := 0; i19 < 4; i19++ {
fs18 = append(fs18, func() int { i19 += 0; return i19 })
if i19 == 1 { i19++; continue }
}
for n, f := range fs18 {
out("1396.5", n, f(), f())
}
}
a20, b21 := complex128(complex(7, -6)), complex(float64(0), 5)
_, _ = a20, b21
c22 := a20*b21
_ = c22
out("1396.6", c22, a20+b21, a20-b21*2i, -a20, a20 == b21, real(c22), imag(c22) + 1, c22 / 2, a20 / (0+4i))
c22 -= a20
c22++
out("1396.7", c22, any(c22) == any(a20), map[complex128]int{a20: 1}[a20])
func() {
defer func() { out("1396.8", recover()) }()
defer func() {
defer func() { out("1396.9", recover()) }()
panic("inner")
}()
panic(id[int](int(9223372036854775807)) &^ int(0o777777777777777777776))
}()
x23 := int16(id[int16](int16(0)))
_ = x23
out("1396.10", x23, int32(x23), uint32(int32(x23)), uint8(uint32(int32(x23))))
out("1396.11", float32(x23), float64(x23), float32(float64(x23)))
x24 := float64(x23) / 3
_ = x24
out("1396.12", x24, float32(x24), float64(x24), int64(int16(f2i(float64(x24)))), uint8(f2i(float64(x24))))
return string(cut(fmt.Sprint(string(cut(fmt.Sprint("a \U0001F600")))))), (id[uint16](uint16(3)) ^ uint16(30253)) >> (id[int32](int32(3)) & 7)
}

var p1396_G25 p1396_T2 = p1396_T2(1) & (id[p1396_T2](p1396_T2(11745641973313604884)) ^ p1396_T2(2))

var p1396_G26 int = (id[int](int(2)) ^ int(9223372036854775806)) >> (id[int16](int16(2)) * int16(0x7fff) & 63)

func p1396_main() {
p1396_G26 ^= p1396_G26 | any(int(p1396_G26)).(int)
p1396_G26 &^= p1396_G26
x27 := int(p1396_G26)
_ = x27
out("1396.13", x27, int64(x27), uint64(int64(x27)), uint8(uint64(int64(x27))))
out("1396.14", float32(x27), float64(x27), float32(float64(x27)))
x28 := float64(x27) / 3
_ = x28
out("1396.15", x28, float32(x28), float64(x28), int64(int32(f2i(float64(x28)))), uint8(f2i(float64(x28))))
var v29 *bool = ptrto(bool(tr("1396.16", p1396_G26 <= p1396_G26)))
_ = v29
a30 := [2]string{string(cut(string(id[string]("xyza\n") + ""))), string(func(s33 string, n uint) string { return s33[n%uint(len(s33)+1):] }("\xff\"a\xed\xa0\x80", id[uint](uint(0))))}
_ = a30
a31, p32 := a30, &a30
_, _ = a31, p32
for i, x := range a30 {
a30[(i+1)%2] = x
}
out("1396.17", a30, a31, a30 == a31, *p32 == a30)
for i, x := range p32 {
p32[(i+1)%2] = x
}
out("1396.18", a30, len(p32))
func(x [2]string) { x[0] = string(func(s34 string, n uint) string { return s34[n%uint(len(s34)+1):] }("\xff\u00e9bc", id[uint](uint(3)))); out("1396.19", x) }(a30)
out("1396.20", a30)
g35 := [2][2]string{a31, *p32}
_ = g35
g35[1][0], g35[0] = g35[0][1], g35[1]
out("1396.21", g35)
f37 := func(a36 uint16) float64 {
p1396_G26, p1396_G26 = p1396_f10(), p1396_G26 & int(id[int8](int8(-128)))
c38, c39 := make(chan int, 1), make(chan string, 1)
_, _ = c38, c39
var n40 chan int
_ = n40
select {
case n40 <- 1:
case x := <-c38:
out("1396.22", x)
default:
out("1396.23", "none")
}
func() {
defer func() { out("1396.24", recover()) }()
defer func() { func() { out("1396.25", recover()) }() }()
panic(int(id[int8](int8(-128))))
}()
return float64(float64(id[float64](float64(1e-3)) + float64(1.0000001)) - float64(id[float32](float32(-7.75))))
}
v41 := f37(uint16(8))
_ = v41
_ = v41
out("1396.26", v41)
v42 := f37(^tr("1396.27", id[uint16](uint16(0))))
_ = v42
_ = v42
out("1396.28", v42)
v43 := any(any(p1396_T2(p1396_G25)))
_ = v43
_ = v43
out("1396.29", v43, p1396_G25, p1396_G26)
a30[1] += string(cut(string("\x00\u00e9bc" + a30[0])))
a30[1] = string(cut(string(a30[1])))
out("1396.30", p1396_G25, v42, v41, p1396_G26, v43, a30)
}

// program 1443
type p1443_T1 float32

type p1443_T2 struct {
	F0 p1443_T1
}

func p1443_f3(a4 uint32) (r5 [4]bool) {
g6 := 0
_ = g6
L7:
g6++
{
if (p1443_T1(id[float64](float64(0.1))) > p1443_T1(id[p1443_T1](p1443_T1(3)) * p1443_T1(1e10))) {
return r5
}
a4 = func() uint32 { if (r5[3] != r5[a4%4]) && true { return (a4 - a4) * a4 }; return (a4 - uint32(1)) &^ (a4 ^ a4) }()
}
if g6 < 2 {
goto L7
}
{
if (!(true && r5[0])) {
r5 = ([4]bool{3: r5[a4%4]})
goto L9
}
{
a4 /= uint32(id[uint](uint(18446744073709551614))) | 1
var v10 p1443_T2
_ = v10
}
L9:
;
}
return
}

func p1443_f11(a12 p1443_T2) p1443_T1 {
for v13 := range 1 {
_ = v13
g15 := 0
_ = g15
L16:
g15++
{
v13 = v13
v13 = func() int { if (id[int32](int32(-20)) == int32(0)) && v13 == v13 { return max(v13 & v13, v13, v13) }; return (v13 + v13) >> (v13 & 127) }()
}
if g15 < 4 {
goto L16
}
}
if false {
v17 := ([4]uintptr{uintptr(id[int32](int32(1))) << (id[uint32](uint32(0)) & uint32(2) & 71), uintptr(id[uintptr](uintptr(10))) ^ any(uintptr(uintptr(0b0))).(uintptr)})
_ = v17
_ = v17
}
var v18 [2]uint8 = ([2]uint8{0: uint8(0o377)})
_ = v18
var v19 p1443_T1 = p1443_T1(p1443_T1(a12.F0 * p1443_T1(a12.F0 - a12.F0)) / p1443_T1(min(a12.F0, p1443_T1(16777217)) + p1443_T1(a12.F0 - a12.F0)))
_ = v19
return a12.F0
}

func p1443_f20(a21 map[int][2]string, a22 p1443_T2)  {
const k23 = ((65537 - 3) << 2)
out("1443.1", int32(k23), int32(((65537 - 3) << 2)), float32(k23), float64(k23), complex128(complex(k23, 1)), complex64(k23 + 2i), k23 < (-('9' + 1000)))
const v24 uint8 = 157
_ = v24
out("1443.2", v24 / 3, v24 % 7, v24 >> 2, v24 &^ 5)
v25 := (map[bool]p1443_T1{true: a22.F0})
_ = v25
_ = v25
w26 := 0
_ = w26
for w26 < 3 {
w26++
for v28, v29 := range "\"bc\x00世" {
out("1443.3", v28, v29)
v25 = v25
}
a22.F0 *= p1443_T1(p1443_f11(a22) / v25[false])
}
}

var p1443_G31 map[bool]int8 = (map[bool]int8{})

type p1443_M38 int32

func (m p1443_M38) Val(x int32) p1443_M38 { return p1443_M38(int32(1<<(id[uint](uint(0))&63)) & (x | int32(0b10))) }

func (m *p1443_M38) Inc() *p1443_M38 {
	*m += 3
	return m
}

func (m *p1443_M38) Do(x int32) { v := *m; { m := v; _ = m; *(&v) = p1443_M38(int32(2)) }; *m = v }

func (m p1443_M38) String() string { return fmt.Sprintf("<%d>", int32(m)) }

type p1443_O44 struct {
	f  func(int) int
	gs [2]func() p1443_O44
	n  int
}

func (o *p1443_O44) Add(k int) int {
	o.n += k
	return o.n
}

func p1443_main() {
s32 := [][3]uint32{([3]uint32{uint32(0o2), uint32(0)}), ([3]uint32{uint32(0)}), ([3]uint32{0: uint32(0)})}
_ = s32
s33 := s32[1:2]
_ = s33
out("1443.4", s33, len(s33), cap(s33))
out("1443.5", copy(s32[3:], s32[2:]))
out("1443.6", s32, s33, len(s33), cap(s33))
s34 := append([][3]uint32(nil), s33...)
_ = s34
_ = s34
s35 := make([][][3]uint32, 3)
_ = s35
for i := range s35 {
s35[i] = append(s35[i], s32...)
s35[i][i] = ([3]uint32{0: uint32(0)})
}
out("1443.7", s35)
if v36 := float32(float32(float32(id[int8](int8(-128))) + float32(id[float32](float32(-7.75)) / id[float32](float32(-1e30))))); v36 == v36 && (float32(v36 * v36) == -v36) {
v36 = v36
d37 := make(chan string, 4)
_ = d37
go func() {
defer close(d37)
defer func() { d37 <- fmt.Sprint("r", recover()) }()
func() { defer func() { d37 <- "inner" }(); return }()
d37 <- "after"
}()
for x := range d37 { out("1443.8", x) }
}
m39 := p1443_M38(int32(id[uint32](uint32(2))))
_ = m39
g40, h41 := m39.Val, m39.Inc
_, _ = g40, h41
var i42 any = m39
m39.Inc().Inc()
h41()
m39.Do(id[int32](int32(-244845312)) >> 65)
out("1443.9", m39, g40(2), i42, i42 == any(m39), i42.(p1443_M38).Val(1))
out("1443.10", (*p1443_M38).Inc(&m39) == &m39)
out("1443.11", m39)
for _, f := range []func(int32) p1443_M38{m39.Val, m39.Val} {
m39++
out("1443.12", f(1))
}
{
defer func(f func(int32) p1443_M38) { out("1443.13", f(1)) }(m39.Val)
m39--
}
out("1443.14", s32)
try("1443.15", func() {
var f func(int) int
f(3)
})
o45 := p1443_O44{n: 9}
_ = o45
o45.f = o45.Add
o45.gs[1] = func() p1443_O44 { o45.n *= 2; return o45 }
h46 := o45.gs[1]()
_ = h46
out("1443.16", h46.n, h46.gs[0] == nil)
out("1443.17", h46.f(4))
out("1443.18", o45.n, h46.n)
m47 := map[string]func(...string) func() string{"j": func(a ...string) func() string { return func() string { a[0] += "!"; return strings.Join(a, "-") } }}
_ = m47
k48 := []string{"p", "q"}
_ = k48
k48f := m47["j"](k48...)
_ = k48f
out("1443.19", k48f())
out("1443.20", k48, m47["j"]("z")())
func(f func() int) { defer func() { out("1443.21", f()) }(); out("1443.22", f()) }(func() int { return o45.Add(1) })
out("1443.23", s32)
out("1443.24", s32)
}

// program 1466
type p1466_T1 struct {
	F0 uint8
}

type p1466_T2 float32

func p1466_f3(a4 p1466_T1, a5 uint16) uint32 {
v6 := p1466_T2(p1466_T2(p1466_T2((p1466_T2(id[float32](float32(0.1))) / p1466_T2(id[p1466_T2](p1466_T2(1e-3)) * p1466_T2(16777217)))) - p1466_T2(p1466_T2(-7.75) / func() p1466_T2 { if true { return p1466_T2(3) }; return p1466_T2(1e10) }())))
_ = v6
_ = v6
v6 += v6
return id[uint32](uint32(3)) | uint32(4294967295) - uint32(0)
}

func p1466_f7(a8 string) uintptr {
if v9 := float32(float32(float32(id[float64](float64(0.1))))); v9 == v9 && (+id[int32](int32(2147483647)) >= id[int32](int32(-2147483648)) >> id[uint](uint(3))) {
w10 := 0
_ = w10
for w10 < 5 {
w10++
if (id[int](int(9223372036854775806)) >> (id[int64](int64(-9223372036854775808)) & 7) < w10 / (w10 | 1)) {
return uintptr(len(a8))
}
v9 *= float32(id[uint32](uint32(0)))
var v12 p1466_T1
_ = v12
}
}
a8 += string(cut(string(a8 + a8)))
a8 = string(cut(string(a8)))
return [...]uintptr{uintptr(0x0), uintptr(2), uintptr(18446744073709551615)}[2] / 16
}

func p1466_f13(a14 p1466_T2, a15 float32, a16 uintptr) p1466_T2 {
for v17 := range int(2) {
_ = v17
a15 += float32(float32((a15 + a15)) * a15)
}
for v19 := range int64(0) {
_ = v19
v19 &= v19
a14 = a14
a16 <<= id[uint8](uint8(1)) << (id[uint16](uint16(65534)) & uint16(65534))
}
a14 = a14
a14, a16 = a14, uintptr(1<<(uint(id[int64](int64(2)))&7))
return p1466_T2(a14 - p1466_T2(a14 / a14))
}

func p1466_f21(a22 map[int]p1466_T1)  {
c23, c24 := make(chan int, 1), make(chan string, 1)
_, _ = c23, c24
var n25 chan int
_ = n25
m26 := map[string]int{}
_ = m26
x27 := []int{0, 0}
_ = x27
c23 <- 5
select {
case m26[tr("1466.1", "k")] = <-c23:
}
c23 <- 6
select {
case x27[1] = <-c23:
}
out("1466.2", m26, x27)
switch x28 := any(p1466_T1((p1466_T1{uint8(254)}))).(type) {
case p1466_T1, map[int]uint:
out("1466.3", x28)
try("1466.5", func() {
for i := range func(y func(int) bool) { y(1); y(2) } {
out("1466.4", i)
break
}
})
default:
out("1466.6", fmt.Sprintf("%T", x28))
}
x29 := -(id[int8](int8(-128)) + int8(-128))
_ = x29
switch y30 := x29 & 7; {
case y30 < 2, y30 == 5:
out("1466.7", "a", y30)
case y30 == 3:
y30 := "in"
_ = y30
out("1466.8", y30)
fallthrough
default:
out("1466.9", "d", y30)
}
if y30 := x29 % 3; y30 == 0 {
out("1466.10", y30)
} else if y30b := y30 + 1; y30b > 1 {
out("1466.11", y30, y30b)
} else {
out("1466.12", y30b, y30)
}
switch y30, k := x29, any(x29); v := k.(type) {
case string, nil:
out("1466.13", v, y30)
case int8:
out("1466.14", v+1 == y30+1)
}
}

var p1466_G31 any = any(bool(false))

var p1466_G32 p1466_T1 = (p1466_T1{func() uint8 { if false { return uint8(3) }; return uint8(255) }()})

type p1466_S39 struct {
	X uint8
	Y [2]int8
}

func p1466_main() {
v33 := int16(^(id[int16](int16(3)) | int16(3585)))
_ = v33
p34 := &v33
_ = p34
p35 := &p34
_ = p35
**p35 = v33 / 1
out("1466.15", v33, *p34)
*p35 = new(int16)
out("1466.16", p34 == &v33, *p34, *p34 == v33)
*p34, *p35 = tr("1466.17", v33), &v33
out("1466.18", *p34, p34 == *p35)
m36 := map[string]bool{"k1": false, "ab": (p1466_G32) != (p1466_G32)}
_ = m36
m36[""] = [...]bool{(p1466_G31) != (p1466_G31), id[p1466_T2](p1466_T2(0.5)) != p1466_T2(1e-3)}[uint(v33)%2]
delete(m36, "k1")
out("1466.19", len(m36))
out("1466.20", m36)
n37 := 0
_ = n37
for k, v := range m36 {
_, _ = k, v
n37 += len(fmt.Sprint(k, v))
}
out("1466.21", n37, len(m36))
out("1466.22", v33, p1466_G31, p1466_G32)
a38 := [3]int{tr("1466.23", 2), 2: tr("1466.24", 0), 1: tr("1466.25", 0)}
_ = a38
a38[tr("1466.26", 1)], a38[tr("1466.27", 0)] = tr("1466.28", 1), tr("1466.29", 1)
out("1466.30", a38)
out("1466.31", p1466_G31, p1466_G32, v33)
func() {
defer func() { out("1466.32", recover()) }()
func() {
defer func() { x := recover(); out("1466.33", x); panic(fmt.Sprint(x, "!")) }()
panic((id[int](int(-26)) * int(9223372036854775806)))
}()
}()
m40 := map[p1466_S39][]int{}
_ = m40
m41 := map[string]p1466_S39{"a": {p1466_G32.F0 | p1466_G32.F0, [2]int8{1, 2}}}
_ = m41
m42 := map[any]map[int]uint8{}
_ = m42
for i43 := range 5 {
m40[p1466_S39{uint8(i43 % 2), [2]int8{int8(i43), 1}}] = append(m40[p1466_S39{uint8(i43 % 2), [2]int8{int8(i43), 1}}], i43)
}
out("1466.34", len(m40), m40[p1466_S39{0, [2]int8{0, 1}}], m40[p1466_S39{}] == nil, m41["a"].Y[uint(v33)%2], m41["b"].X, len(m41["b"].Y))
m42["s"] = map[int]uint8{1: 2}
m42["s"][1] += 3
m42["s"][2]--
out("1466.35", m42["s"], m42[[1]string{"x"}][1], len(m42))
c44 := map[int]bool{}
_ = c44
for k45 := range 9 { c44[k45] = k45%3 == 0 }
for k45, v := range c44 { if v { delete(c44, k45) } }
out("1466.36", len(c44), c44)
p1466_G32.F0 |= (p1466_G32.F0 + p1466_G32.F0) << ((id[uint](uint(95)) ^ uint(80)) & 71)
v33 |= v33 << (id[uint](uint(13608333824981862397)) & 71) ^ v33
out("1466.37", min(id[int32](int32(2)) + int32(-2147483648), id[int32](int32(-1209215146)) + int32(2)), max(id[int32](int32(2)) + int32(-2147483648), id[int32](int32(-1209215146)) + int32(2)))
z46 := complex(float32(-2), float32(2))
_ = z46
z46 = z46*z46 + 3 - 3i
out("1466.38", z46, real(z46), imag(z46), z46 == z46, -z46)
out("1466.39", p1466_G32, v33, p1466_G31)
}

func main() {
	run(26, p26_main)
	run(28, p28_main)
	run(104, p104_main)
	run(120, p120_main)
	run(169, p169_main)
	run(170, p170_main)
	run(316, p316_main)
	run(347, p347_main)
	run(356, p356_main)
	run(369, p369_main)
	run(378, p378_main)
	run(404, p404_main)
	run(421, p421_main)
	run(517, p517_main)
	run(521, p521_main)
	run(658, p658_main)
	run(874, p874_main)
	run(900, p900_main)
	run(918, p918_main)
	run(979, p979_main)
	run(999, p999_main)
	run(1011, p1011_main)
	run(1019, p1019_main)
	run(1070, p1070_main)
	run(1081, p1081_main)
	run(1167, p1167_main)
	run(1214, p1214_main)
	run(1216, p1216_main)
	run(1256, p1256_main)
	run(1321, p1321_main)
	run(1396, p1396_main)
	run(1443, p1443_main)
	run(1466, p1466_main)
}
