// The sample of CR11's Go slice 2's smaller classes (doc/core/SPEC.md §28.11, A4 of the open list): method expressions,
// unsafe's builtins, composite literals (an elided pointer's, a promoted field's key), an index of a type parameter, a
// range over a function, package variables' initializers, a blank method (never built, its body checked), package names
// spelled as predeclared ones (true, nil).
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

// true and nil are the package's: a function and a variable
func true() int { return nil + 1 }

var nil = 41

var late = early * 2

var early, scaled = 31, pt{1, 2}.sum() * 10

func size[T any](x T) uintptr { return unsafe.Sizeof(x) }

type inner struct{ b, c string }

type outer struct {
	a int
	inner
}

func pairs(n int) func(yield func(int, string) bool) {
	return func(yield func(int, string) bool) {
		for i := 0; i < n; i++ {
			if !yield(i*i, fmt.Sprint("p", i)) {
				return
			}
		}
	}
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
	for k, v := range pairs(5) {
		if k > 4 {
			break
		}
		fmt.Print(k, v, " ")
	}
	fmt.Println()
	fmt.Println(early, late, scaled, true(), nil)
}

func (p pt) _() { p.x++ }

var _ = note("main")
