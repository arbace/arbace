// The Go sample of CR11's Go slice 1 (doc/core/SPEC.md §25, queue 708): each part of the lowering once, read with goi's
// checker, lowered into one unit, printed, read back, checked and lifted to these bytes.

package main

type point struct {
	x, y int
}

type shape interface {
	area() int
}

type rect struct {
	min, max point
}

func (r *rect) area() int {
	return (r.max.x - r.min.x) * (r.max.y - r.min.y)
}

type circle struct{ r int }

func (c circle) area() int { return 3 * c.r * c.r }

var total int

var a, b = 1, "two"

// interior pointers: a field's address, an element's
func move(p *point, dx int) {
	p.x += dx
	p.y++
}

func pointers() int {
	r := &rect{max: point{2, 3}}
	move(&r.max, 1)
	xs := [3]int{1, 2, 3}
	q := &xs[1]
	*q = 7
	return r.area() + xs[1]
}

// interfaces and type switches
func kinds(ss []shape) (n int) {
	for _, s := range ss {
		switch v := s.(type) {
		case *rect:
			n += v.area()
		case circle:
			n += v.r
		default:
			n--
		}
	}
	return
}

// slices, maps and strings
func words(s string) map[string]int {
	m := make(map[string]int)
	var cur []byte
	for i := 0; i < len(s); i++ {
		if s[i] == ' ' {
			m[string(cur)]++
			cur = cur[:0]
			continue
		}
		cur = append(cur, s[i])
	}
	if len(cur) > 0 {
		m[string(cur)]++
	}
	delete(m, "")
	return m
}

// goroutines, channels and select
func pipeline(n int) int {
	ch := make(chan int)
	done := make(chan bool, 1)
	go func() {
		for i := 0; i < n; i++ {
			ch <- i
		}
		close(ch)
	}()
	sum := 0
	for {
		select {
		case v, ok := <-ch:
			if !ok {
				done <- true
				return sum + len(done)
			}
			sum += v
		}
	}
}

// defer, panic and recover
func safeDiv(x, y int) (q int, err string) {
	defer func() {
		if r := recover(); r != nil {
			err = "divide"
		}
	}()
	q = x / y
	return
}

func main() {
	total = pointers() + kinds([]shape{&rect{max: point{1, 1}}, circle{2}})
	m := words("a b a")
	q, err := safeDiv(7, 0)
	println(total, m["a"], pipeline(4), q, err, a, b)
}
