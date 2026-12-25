// Package hand has an element of each kind of list a form can be added to by hand (print-semicolon-1224).
package hand

import (
	"errors"
	"strings"
)

import "sort"

const one = 1

const (
	two   = 2
	three = 3
)

var (
	a, b int
	c    = []string{
		"x",
		"y",
	}
)

type (
	pair struct {
		x, y int
		name string
	}
	reader interface {
		Read(n int) error
		Close()
	}
)

var err = errors.New("e")

func (p *pair) Read(n int) error {
	if n > 0 {
		p.x = n
	}
	p.y++
	if m := n * 2; m > two {
		return err
	} else if m < 0 {
		p.name = strings.Repeat("a", 3)
	}
	for i := 0; i < n; i++ {
		p.x += i
	}
	return nil
}

func (p *pair) Close() {}

func pick(r reader, ch chan int) (n int) {
	switch v := r.(type) {
	case *pair:
		n = v.x
	case nil:
		n = three
	default:
		r.Close()
	}
	switch {
	case n > 1:
		n--
	case n < 0:
		n++
		fallthrough
	default:
		n = one
	}
	select {
	case v := <-ch:
		n = v
	default:
	}
	x, y := 1, 2; n = x
	n += y; n = -3;
	var z int
	func() { z++; n += z }()
	defer func() { a = 0 }()
	go r.Close()
loop:
	for {
		break loop
	}
	m := map[string]int{"a": 1, "b": 2}
	delete(m, "a")
	s := pair{
		x: 1,
		y: 2,
	}
	sort.Strings(c)
	return n + s.x + len(m)
}
