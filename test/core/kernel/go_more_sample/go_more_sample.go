// The sample of CR11's Go slice 2's smaller classes (doc/core/SPEC.md §28.11, A4 of the open list): method expressions.
package main

import "fmt"

type pt struct{ x, y int }

func (p pt) sum() int { return p.x + p.y }

func (p pt) area() int { return p.x * p.y }

func (p *pt) scale(k int) { p.x *= k; p.y *= k }

type shape interface{ area() int }

func main() {
	f := pt.sum
	g := (*pt).scale
	h := shape.area
	p := pt{2, 3}
	g(&p, 10)
	fmt.Println(f(p), h(p))
}
