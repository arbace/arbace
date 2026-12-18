// The sample of CR11's Go slice 2 (doc/core/SPEC.md §28, queue 716): run by the core's evaluator over goi's machine and by
// goi, its output equal; each control of test/core/kernel/go-run-controls.txt changes its unit, and the evaluator's output
// must then differ. A panic's value through a deferred recover, the defers' order, a select of two arms, directed channels
// between goroutines, a method through a pointer, constants.

package main

import "fmt"

type stack struct{ xs []int }

func (s *stack) push(v int) { s.xs = append(s.xs, v) }

func (s *stack) size() int { return len(s.xs) }

func produce(out chan<- int, n int) {
	for i := 1; i <= n; i++ {
		out <- i * 10
	}
	close(out)
}

func consume(in <-chan int, st *stack) int {
	s := 0
	for v := range in {
		st.push(v)
		s += v
	}
	return s
}

func guard(v int) (msg string) {
	defer func() {
		if r := recover(); r != nil {
			msg = fmt.Sprint("recovered ", r)
		}
	}()
	if v > 2 {
		panic(v * 100)
	}
	return "none"
}

func order() (s string) {
	for i := 0; i < 3; i++ {
		defer func(k int) { s += fmt.Sprint(k) }(i)
	}
	s = "d:"
	return
}

func pick(which int) string {
	a := make(chan string, 1)
	b := make(chan string, 1)
	if which == 0 {
		a <- "A"
	} else {
		b <- "B"
	}
	select {
	case v := <-a:
		return "a=" + v
	case v := <-b:
		return "b=" + v
	}
}

func main() {
	ch := make(chan int)
	st := &stack{}
	go produce(ch, 4)
	sum := consume(ch, st)
	fmt.Println(sum-st.size(), guard(1), guard(3), order(), pick(0), pick(1))
}
