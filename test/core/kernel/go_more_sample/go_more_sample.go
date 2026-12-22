// The sample of CR11's Go slice 2's smaller classes (doc/core/SPEC.md §28.11, A4 of the open list): method expressions,
// unsafe's builtins, composite literals (an elided pointer's, a promoted field's key), an index of a type parameter.
package main

import (
	"fmt"
	"unsafe"
)

type pt struct{ x, y int }

func (p pt) sum() int { return p.x + p.y }

func (p pt) area() int { return p.x * p.y }

func (p *pt) scale(k int) { p.x *= k; p.y *= k }

type shape interface{ area() int }

func size[T any](x T) uintptr { return unsafe.Sizeof(x) }

type inner struct{ b, c string }

type outer struct {
	a int
	inner
}

func second[T interface{ []int64 | [3]int64 }](x T) int64 {
	p := &x[1]
	return *p
}

func main() {
	f := pt.sum
	g := (*pt).scale
	h := shape.area
	p := pt{2, 3}
	g(&p, 10)
	fmt.Println(f(p), h(p))
	b := []byte("hello")
	s := unsafe.String(unsafe.SliceData(b), 4)
	q := (*byte)(unsafe.Add(unsafe.Pointer(unsafe.StringData("world")), 1))
	fmt.Println(s, string(*q), size(int32(0)), size("ab"))
	ps := []*pt{{1, 2}, {3, 4}}
	o := outer{a: 1, b: "pro"}
	fmt.Println(ps[1].sum(), o.a, o.b, second([]int64{4, 5, 6}), second([3]int64{7, 8, 9}))
}
