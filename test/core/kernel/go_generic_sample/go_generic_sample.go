// The generic sample of CR11's Go slice 2 (doc/core/SPEC.md §28.9): generic functions and a generic type's methods on the
// core's evaluator, each instance's type arguments the unit's (:targs), its body compiled once and instantiated by goi.
package main

import "fmt"

type Number interface{ ~int | ~float64 }

func Sum[T Number](xs []T) T {
	var s T
	for _, x := range xs {
		s += x
	}
	return s
}

func Map[T, U any](xs []T, f func(T) U) []U {
	out := []U{}
	for _, x := range xs {
		out = append(out, f(x))
	}
	return out
}

type Stack[T any] struct{ items []T }

func (s *Stack[T]) Push(v T) { s.items = append(s.items, v) }

func (s *Stack[T]) Pop() (T, bool) {
	var zero T
	if len(s.items) == 0 {
		return zero, false
	}
	v := s.items[len(s.items)-1]
	s.items = s.items[:len(s.items)-1]
	return v, true
}

type celsius int

func (c celsius) String() string { return fmt.Sprintf("%d°C", int(c)) }

func Join[T fmt.Stringer](xs []T) string {
	r := ""
	for i, x := range xs {
		if i > 0 {
			r += ","
		}
		r += x.String()
	}
	return r
}

func Twice[T Number](xs []T) T { return Sum(xs) * 2 }

func First[T any](ch chan T) (any, bool) {
	var v any
	var ok bool
	v, ok = <-ch
	return v, ok
}

func Double[S ~[]E, E Number](s S) S {
	r := make(S, len(s))
	for i, v := range s {
		r[i] = v + v
	}
	return r
}

func Copy[M ~map[K]V, K comparable, V any](m M) M {
	out := make(M, len(m))
	for k, v := range m {
		out[k] = v
	}
	return out
}

type boxed[T any] interface{ ~struct{ V T } }

func Wrap[W boxed[T], T any](v T) W { return W{V: v} }

// a generic method (go1.27): its instance taken as a value
func (s *Stack[T]) Each[U any](f func(T) U) []U {
	var out []U
	for _, v := range s.items {
		out = append(out, f(v))
	}
	return out
}

// a local type of a generic body: one per instance (gc's mark[int], mark[string])
func Local[A any]() any {
	type mark int
	return mark(1)
}

func main() {
	fmt.Println(Sum([]int{1, 2, 3}), Sum([]float64{0.5, 0.25}))
	sq := Map[int, string]
	fmt.Println(sq([]int{4, 5}, func(i int) string { return fmt.Sprint(i * i) }))
	st := &Stack[string]{}
	st.Push("a")
	st.Push("b")
	v, ok := st.Pop()
	fmt.Println(v, ok, len(st.items))
	fmt.Println(Join([]celsius{20, 37}))
	fmt.Println(Twice([]celsius{1, 2}))
	c := make(chan celsius, 1)
	c <- 7
	fmt.Println(First(c))
	fmt.Println(Double([]celsius{1, 5}), len(Copy(map[string]int{"a": 1, "b": 2})), Wrap[struct{ V int }](8))
	fmt.Printf("%T %T %v\n", Local[int](), Local[string](), Local[int]() == Local[string]())
	st.Push("cd")
	each := st.Each[int]
	fmt.Println(each(func(s string) int { return len(s) * 10 }))
}
