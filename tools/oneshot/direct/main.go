// oneshot-1222's model of the route §32.5 designs (doc/core/SPEC.md): what gen-core.py's generator would be under :direct, written by hand as
// the walk would write it. Values are Go's any, integers boxed; the generator's body and its D frames are Go functions, each a
// closure's code called through a variable; a prompt's region runs on an iter.Pull coroutine, a yield allocates the continuation and the record it
// is carried in, a next opens a prompt, tests the one use and switches. No crop's machine is behind it, so it is a lower bound.
//
//	direct switch M D | enter M | mem N D        "T wall_us cpu_ms count", mem: "M bytes_a_suspended_generator"
package main

import (
	"fmt"
	"iter"
	"os"
	"runtime"
	"strconv"
	"syscall"
	"time"
)

type cont struct {
	co   *coro
	used bool
}
type record struct {
	class string
	f     []any
}
type coro struct {
	next  func() (struct{}, bool)
	stop  func()
	yield func(struct{}) bool
	in    any
	out   any
	ended bool
}
type prompt struct {
	tag string
	up  *prompt
	co  *coro
}
type thread struct{ top *prompt }

func add(a, b any) any {
	x, ok := a.(int)
	y, ok2 := b.(int)
	if !ok || !ok2 {
		panic("+")
	}
	return x + y
}
func less(a, b any) bool { return a.(int) < b.(int) }

// run is a prompt whose region runs on co.
func (t *thread) run(co *coro) any {
	p := &prompt{tag: "gen", up: t.top, co: co}
	t.top = p
	co.next()
	t.top = p.up
	v := co.out
	co.out = nil
	return v
}
func (t *thread) prompt(body func(t *thread) any) any {
	co := &coro{}
	co.next, co.stop = iter.Pull(func(y func(struct{}) bool) {
		co.yield = y
		co.out = body(t)
		co.ended = true
	})
	return t.run(co)
}

// capture is a :one capture whose region aborts to its prompt with what carry makes of the continuation.
func (t *thread) capture(carry func(k any) any) any {
	co := t.top.co
	co.out = carry(&cont{co: co})
	if !co.yield(struct{}{}) {
		panic("stopped")
	}
	v := co.in
	co.in = nil
	return v
}
func (t *thread) resume(k any, v any) any {
	c := k.(*cont)
	if c.used {
		panic("a one-shot continuation resumed twice")
	}
	c.used = true
	c.co.in = v
	return t.run(c.co)
}

func gen(depth int) func(t *thread) any {
	var yield = func(t *thread, v any) any {
		return t.capture(func(k any) any { return &record{"yielded", []any{k, v}} })
	}
	var gl = func(t *thread, i any) any {
		for {
			yield(t, i)
			i = add(i, 1)
		}
	}
	var dp func(t *thread, d any) any
	dp = func(t *thread, d any) any {
		if less(0, d) {
			return add(dp(t, add(d, -1)), 1)
		}
		return gl(t, 0)
	}
	return func(t *thread) any { return dp(t, depth) }
}

func cpu() time.Duration {
	var ru syscall.Rusage
	syscall.Getrusage(syscall.RUSAGE_SELF, &ru)
	return time.Duration(ru.Utime.Nano() + ru.Stime.Nano())
}
func timed(n int, f func()) {
	t0, c0 := time.Now(), cpu()
	f()
	fmt.Println("T", time.Since(t0).Microseconds(), (cpu() - c0).Milliseconds(), n)
}
func held() uint64 {
	runtime.GC()
	runtime.GC()
	var m runtime.MemStats
	runtime.ReadMemStats(&m)
	return m.HeapAlloc + m.StackInuse
}

func main() {
	arg := func(i int) int { n, _ := strconv.Atoi(os.Args[i]); return n }
	t, n := &thread{}, arg(2)
	switch os.Args[1] {
	case "switch":
		r := t.prompt(gen(arg(3)))
		timed(n, func() {
			for i := any(0); less(i, n); i = add(i, 1) {
				r = t.resume(r.(*record).f[0], nil)
			}
		})
	case "enter":
		timed(n, func() {
			for i := any(0); less(i, n); i = add(i, 1) {
				t.prompt(func(t *thread) any { return i })
			}
		})
	case "mem":
		all, m0 := make([]any, n), held()
		for i := range all {
			all[i] = t.prompt(gen(arg(3)))
		}
		fmt.Println("M", (held()-m0)/uint64(n))
		runtime.KeepAlive(all)
	}
}
