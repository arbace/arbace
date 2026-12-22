// Queue 704's probes (tools/oneshot/oneshot.sh) (doc/core/SPEC.md §19.3): a suspended fiber as a goroutine hand-off against iter.Pull's coroutine switch.
//
//	gofib -mode chan|oichan|pull -op switch|mem|rr|create [-n N] [-m M] [-depth D]
//
// chan:   the fiber a goroutine, resume and suspend each an unbuffered channel send the other side receives;
// oichan: oi's hand-off (go/arbace/oi/thread.ae): the interpreter's lock released before each send and taken after each
//
//	receive, and a new reply channel made at each resume (oi's resumeN);
//
// pull:   the fiber a coroutine of iter.Pull: resume its next, suspend its yield (coremanaged's coro.ae, jsi's coro.ae).
//
// switch: one fiber, M round trips (a resume and a suspend each); mem: N fibers started and suspended, the Go heap, the
// stacks and the RSS before and after (after runtime.GC); rr: N fibers live, M round trips resumed round robin; create
// (chan and pull): M fibers each started and run to its end at once (a handler entered and left).
// -depth D: each fiber recurses D frames (about 128 bytes of locals each) before it starts yielding, so its stack holds an
// interpreter-like depth while it is suspended. One line on stdout: key=value pairs.
package main

import (
	"flag"
	"fmt"
	"iter"
	"os"
	"runtime"
	"strings"
	"sync"
	"syscall"
	"time"
)

type fiber interface {
	resume(v int) int
	stop()
}

// --- chan ---

type chanFiber struct{ in, out chan int }

func newChan(depth int) fiber {
	f := &chanFiber{in: make(chan int), out: make(chan int)}
	go func() {
		deep(depth, func() {
			for v := range f.in {
				f.out <- v + 1
			}
		})
	}()
	return f
}
func (f *chanFiber) resume(v int) int { f.in <- v; return <-f.out }
func (f *chanFiber) stop()            { close(f.in) }

// --- oichan: oi's hand-off ---

var gil sync.Mutex

type resumeMsg struct {
	arg   int
	reply chan int
}

type oiFiber struct {
	resumeCh chan resumeMsg
	reply    chan int
}

func newOi() *oiFiber { return &oiFiber{resumeCh: make(chan resumeMsg)} }

func (f *oiFiber) start(depth int, first chan int) {
	f.reply = first
	go func() {
		gil.Lock()
		deep(depth, func() {
			v := 0
			for {
				// suspend: the lock released, the effect sent to the parent, the next resume awaited, the lock taken
				r := f.reply
				gil.Unlock()
				r <- v + 1
				m, ok := <-f.resumeCh
				gil.Lock()
				if !ok {
					gil.Unlock()
					runtime.Goexit()
				}
				f.reply = m.reply
				v = m.arg
			}
		})
	}()
}

func (f *oiFiber) stop() { close(f.resumeCh) }

// --- pull ---

type pullFiber struct {
	next func() (int, bool)
	st   func()
	in   int
}

func newPull(depth int) fiber {
	f := &pullFiber{}
	f.next, f.st = iter.Pull(func(yield func(int) bool) {
		deep(depth, func() {
			for {
				if !yield(f.in + 1) {
					return
				}
			}
		})
	})
	return f
}
func (f *pullFiber) resume(v int) int { f.in = v; r, _ := f.next(); return r }
func (f *pullFiber) stop()            { f.st() }

// deep recurses d frames of about 128 bytes of locals, then runs body.
//
//go:noinline
func deep(d int, body func()) {
	if d <= 0 {
		body()
		return
	}
	var pad [16]int
	pad[d%16] = d
	deep(d-1, body)
	sink += pad[(d+1)%16]
}

var sink int

// --- measurement ---

func cpuNs() int64 {
	var ru syscall.Rusage
	syscall.Getrusage(syscall.RUSAGE_SELF, &ru)
	return ru.Utime.Nano() + ru.Stime.Nano()
}

func rssKB() int64 {
	b, _ := os.ReadFile("/proc/self/status")
	for _, l := range strings.Split(string(b), "\n") {
		if strings.HasPrefix(l, "VmRSS:") {
			var n int64
			fmt.Sscanf(strings.TrimSpace(l[6:]), "%d", &n)
			return n
		}
	}
	return 0
}

func load() string {
	b, _ := os.ReadFile("/proc/loadavg")
	f := strings.Fields(string(b))
	if len(f) < 3 {
		return "?"
	}
	return f[0] + "/" + f[1] + "/" + f[2]
}

type mem struct{ heap, stack, sys, rss int64 }

func snap() mem {
	runtime.GC()
	runtime.GC()
	var ms runtime.MemStats
	runtime.ReadMemStats(&ms)
	return mem{int64(ms.HeapAlloc), int64(ms.StackInuse), int64(ms.Sys), rssKB() * 1024}
}

func main() {
	mode := flag.String("mode", "pull", "chan|oichan|pull")
	op := flag.String("op", "switch", "switch|mem|rr")
	n := flag.Int("n", 1, "fibers")
	m := flag.Int("m", 1000000, "round trips")
	depth := flag.Int("depth", 0, "frames on each fiber's stack")
	flag.Parse()
	var mk func(int) fiber
	switch *mode {
	case "chan":
		mk = newChan
	case "oichan":
		gil.Lock()
		mk = func(d int) fiber { return &oiDepth{newOi(), d} }
	case "pull":
		mk = newPull
	default:
		fmt.Fprintln(os.Stderr, "mode?")
		os.Exit(2)
	}
	ld := load()
	switch *op {
	case "switch", "rr":
		fs := make([]fiber, *n)
		for i := range fs {
			fs[i] = mk(*depth)
			fs[i].resume(0)
		}
		t0, c0 := time.Now(), cpuNs()
		s := 0
		j := 0
		for i := 0; i < *m; i++ {
			s += fs[j].resume(i)
			j++
			if j == len(fs) {
				j = 0
			}
		}
		wall, cpu := time.Since(t0).Nanoseconds(), cpuNs()-c0
		sink += s
		fmt.Printf("mode=%s op=%s n=%d m=%d depth=%d gomaxprocs=%d wall_s=%.3f cpu_s=%.3f ns_rt=%.1f ns_switch=%.1f cpu_ns_rt=%.1f load=%s\n",
			*mode, *op, *n, *m, *depth, runtime.GOMAXPROCS(0), float64(wall)/1e9, float64(cpu)/1e9,
			float64(wall)/float64(*m), float64(wall)/float64(2**m), float64(cpu)/float64(*m), ld)
	case "create":
		// a fiber started and run to its end at once, M times (a handler installed and left)
		t0, c0 := time.Now(), cpuNs()
		s := 0
		for i := 0; i < *m; i++ {
			switch *mode {
			case "pull":
				next, stop := iter.Pull(func(yield func(int) bool) {})
				_, ok := next()
				stop()
				if !ok {
					s++
				}
			case "chan":
				done := make(chan int)
				go func(i int) { done <- i }(i)
				s += <-done
			}
		}
		wall, cpu := time.Since(t0).Nanoseconds(), cpuNs()-c0
		sink += s
		fmt.Printf("mode=%s op=create m=%d gomaxprocs=%d wall_s=%.3f cpu_s=%.3f ns_each=%.1f cpu_ns_each=%.1f load=%s\n",
			*mode, *m, runtime.GOMAXPROCS(0), float64(wall)/1e9, float64(cpu)/1e9, float64(wall)/float64(*m),
			float64(cpu)/float64(*m), ld)
	case "mem":
		b := snap()
		fs := make([]fiber, *n)
		for i := range fs {
			fs[i] = mk(*depth)
			fs[i].resume(0)
		}
		a := snap()
		per := func(x, y int64) float64 { return float64(y-x) / float64(*n) }
		fmt.Printf("mode=%s op=mem n=%d depth=%d gomaxprocs=%d heap_b=%.0f stack_b=%.0f heap+stack_b=%.0f sys_b=%.0f rss_b=%.0f goroutines=%d load=%s\n",
			*mode, *n, *depth, runtime.GOMAXPROCS(0), per(b.heap, a.heap), per(b.stack, a.stack),
			per(b.heap+b.stack, a.heap+a.stack), per(b.sys, a.sys), per(b.rss, a.rss), runtime.NumGoroutine(), ld)
		runtime.KeepAlive(fs)
	}
}

// oiDepth is an oi fiber, started at its depth on its first resume (oi's runstack: the first message awaited), resumed
// as oi's resumeN (a new reply channel each time).
type oiDepth struct {
	f *oiFiber
	d int
}

func (o *oiDepth) resume(v int) int {
	if o.f.reply == nil {
		reply := make(chan int)
		o.f.start(o.d, reply)
		gil.Unlock()
		r := <-reply
		gil.Lock()
		return r
	}
	reply := make(chan int)
	gil.Unlock()
	o.f.resumeCh <- resumeMsg{arg: v, reply: reply}
	r := <-reply
	gil.Lock()
	return r
}
func (o *oiDepth) stop() { o.f.stop() }
