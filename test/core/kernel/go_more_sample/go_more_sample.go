// The sample of CR11's Go slice 2's smaller classes (doc/core/SPEC.md §28.11, A4 of the open list): method expressions,
// unsafe's builtins.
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
}
