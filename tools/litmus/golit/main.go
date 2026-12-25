// The litmus tests SB and MP in Go (atomics-order-1224 and vh-fence-1224, doc/core/BACKEND-PILOT.md §31.6): two goroutines
// meet before and after each round (atomic stores and loads of their own lines), goroutine 0 counts the outcome.
//
//	sb-plain, mp-plain  plain accesses: the control, the weak outcome allowed
//	sb-atomic           sync/atomic's Store and Load
//	sb-add, mp-add      plain accesses with jrt's old fence between, an atomic Add of 0 (LDADDAL with LSE; without it gc's
//	                    LDAXR/STLXR loop, which lets a later load pass an earlier store)
//	sb-sl, mp-sl        the same with jrt's fence since vh-fence-1224, an atomic Store then an atomic Load (STLR, LDAR)
//	mp-ld               the writer's fence that one, the reader's an atomic Load alone (Unsafe.loadFence before
//	                    vh-fence-1224): LDAR orders nothing before it, so the weak outcome is allowed
//
// Usage: golit TEST [ROUNDS] (10^6 by default); exit 3 when a forbidden outcome is seen. Run with GOMAXPROCS of 2 or more, and
// on arm64 with GODEBUG=cpu.atomics=off too, for gc's fallback without LSE. tools/litmus/run.sh builds it with TamaGo's gc.
package main

import (
	"fmt"
	"os"
	"runtime"
	"strconv"
	"sync/atomic"
)

type line struct {
	v int32
	_ [60]byte
}

var (
	meetc [2]struct {
		n atomic.Int64
		_ [56]byte
	}
	px, py, pd, pf line
	ax, ay         struct {
		v atomic.Int32
		_ [60]byte
	}
	fence  atomic.Int32
	_      [60]byte
	crowd  [8]line
	r      [2][2]int32
	test   string
	rounds = 1000000
)

func meet(me int, k int64) {
	meetc[me].n.Store(k)
	for n := 0; meetc[1-me].n.Load() < k; n++ {
		if n > 4000 {
			runtime.Gosched()
		}
	}
}

//go:noinline
func fenceAdd() { fence.Add(0) }

//go:noinline
func fenceSL() { fence.Store(0); fence.Load() }

// fenceLoad is Unsafe.loadFence before vh-fence-1224: an atomic load alone, which orders nothing before it
//
//go:noinline
func fenceLoad() { fence.Load() }

func sb(me int) {
	for k := range crowd {
		crowd[k].v = 1
	}
	m, o := &px, &py
	am, ao := &ax.v, &ay.v
	if me == 1 {
		m, o, am, ao = &py, &px, &ay.v, &ax.v
	}
	switch test {
	case "sb-plain":
		m.v = 1
		r[me][0] = o.v
	case "sb-atomic":
		am.Store(1)
		r[me][0] = ao.Load()
	case "sb-add":
		m.v = 1
		fenceAdd()
		r[me][0] = o.v
	case "sb-sl":
		m.v = 1
		fenceSL()
		r[me][0] = o.v
	}
}

func mp(me int) {
	f, g := func() {}, func() {}
	switch test {
	case "mp-add":
		f, g = fenceAdd, fenceAdd
	case "mp-sl":
		f, g = fenceSL, fenceSL
	case "mp-ld":
		f, g = fenceSL, fenceLoad
	}
	if me == 0 {
		pd.v = 1
		f()
		pf.v = 1
	} else {
		_ = pd.v
		r[1][0] = pf.v
		g()
		r[1][1] = pd.v
	}
}

func run(me int, done chan bool) {
	var k int64
	isSB := test[:2] == "sb"
	for i := 0; i < rounds; i++ {
		k++
		meet(me, k)
		if isSB {
			sb(me)
		} else {
			mp(me)
		}
		k++
		meet(me, k)
		if me == 0 {
			var v int32
			if isSB {
				v = r[0][0]*2 + r[1][0]
				if v == 0 {
					weak++
				}
			} else {
				v = r[1][0]*2 + r[1][1]
				if v == 2 {
					weak++
				}
			}
			count[v]++
			px.v, py.v, pd.v, pf.v = 0, 0, 0, 0
			ax.v.Store(0)
			ay.v.Store(0)
			r = [2][2]int32{}
		}
	}
	k++
	meet(me, k)
	if done != nil {
		done <- true
	}
}

var count [4]int
var weak int

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "golit TEST [ROUNDS]")
		os.Exit(2)
	}
	test = os.Args[1]
	if len(os.Args) > 2 {
		rounds, _ = strconv.Atoi(os.Args[2])
	}
	done := make(chan bool)
	go run(1, done)
	run(0, nil)
	<-done
	forbidden := test != "sb-plain" && test != "mp-plain" && test != "mp-ld"
	fmt.Printf("%s %d rounds: 0=%d 1=%d 2=%d 3=%d; weak %d, forbidden %v\n", test, rounds, count[0], count[1], count[2], count[3], weak, forbidden)
	if forbidden && weak > 0 {
		os.Exit(3)
	}
}
