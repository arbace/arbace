// The speed program of CR11's Go slice 2 (doc/core/SPEC.md §28, queue 716): run by the core's evaluator over goi's machine
// and by goi, the least of five runs each, interleaved (CR11-16 (a): within a factor of 3). Calls, loops, arithmetic,
// slices, a map, a closure, methods through an interface, a struct's fields, strings, channels and a goroutine.

package main

import "fmt"

type shape interface{ area() int }

type rect struct{ w, h int }

func (r rect) area() int { return r.w * r.h }

type square struct{ s int }

func (q *square) area() int { return q.s * q.s }

func fib(n int) int {
	if n < 2 {
		return n
	}
	return fib(n-1) + fib(n-2)
}

func sieve(n int) int {
	comp := make([]bool, n+1)
	c := 0
	for i := 2; i <= n; i++ {
		if !comp[i] {
			c++
			for j := i * i; j <= n; j += i {
				comp[j] = true
			}
		}
	}
	return c
}

func words(n int) int {
	m := map[string]int{}
	for i := 0; i < n; i++ {
		m[fmt.Sprint(i%97)] += i
	}
	s := 0
	for k, v := range m {
		s += len(k) + v%13
	}
	return s
}

func shapes(n int) int {
	var ss []shape
	for i := 0; i < n; i++ {
		if i%2 == 0 {
			ss = append(ss, rect{i, i + 1})
		} else {
			ss = append(ss, &square{i})
		}
	}
	t := 0
	for _, s := range ss {
		t += s.area() % 1000
	}
	return t
}

func pipeline(n int) int {
	ch := make(chan int, 16)
	done := make(chan int)
	go func() {
		s := 0
		for v := range ch {
			s += v
		}
		done <- s
	}()
	for i := 0; i < n; i++ {
		ch <- i
	}
	close(ch)
	return <-done
}

func main() {
	add := func(a, b int) int { return a + b }
	t := 0
	for i := 0; i < 3; i++ {
		t = add(t, fib(28))
	}
	fmt.Println(t, sieve(4000000), words(300000), shapes(500000), pipeline(500000))
}
