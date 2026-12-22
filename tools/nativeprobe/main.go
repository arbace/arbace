// Command nativeprobe is CR12-P9's probe (doc/core/BACKEND-PILOT.md §13): does a goroutine running mmap'd machine code with
// no exit hold up the garbage collector's stop-the-world? Go's asynchronous preemption (runtime/preempt.go,
// isAsyncSafePoint) preempts only at a PC findfunc knows, and code mapped by the program is not in its table, so the signal
// is acknowledged and the goroutine runs on (signal_unix.go, doSigPreempt); stopTheWorldWithSema waits for its P.
//
// One goroutine runs a countdown loop of N iterations (subs x0, x0, #1; b.ne; ret), mapped as the pilot maps its code
// (mmap RW, mprotect RX) and called through a Go func value; the main goroutine allocates and calls runtime.GC() every
// 20 ms and times each call; a third goroutine ticks every millisecond and records its longest gap. The control runs the same countdown as a Go loop (preemptible since Go 1.14). linux/arm64 only;
// no cgo.
//
// Usage: nativeprobe [-n ITERATIONS] native|go
package main

import (
	"encoding/binary"
	"flag"
	"fmt"
	"os"
	"runtime"
	"sync/atomic"
	"syscall"
	"time"
	"unsafe"
)

type funcval struct{ pc uintptr }

var sink []byte
var result uint64

//go:noinline
func goLoop(n uint64) uint64 {
	for n != 0 {
		n--
	}
	return n
}

func nativeLoop() func(uint64) uint64 {
	words := []uint32{0xf1000400, 0x54ffffe1, 0xd65f03c0} // subs x0, x0, #1; b.ne .-4; ret
	mem, err := syscall.Mmap(-1, 0, 65536, syscall.PROT_READ|syscall.PROT_WRITE, syscall.MAP_PRIVATE|syscall.MAP_ANON)
	if err != nil {
		panic(err)
	}
	for i, w := range words {
		binary.LittleEndian.PutUint32(mem[4*i:], w)
	}
	if err := syscall.Mprotect(mem, syscall.PROT_READ|syscall.PROT_EXEC); err != nil {
		panic(err)
	}
	fv := &funcval{uintptr(unsafe.Pointer(&mem[0]))}
	return *(*func(uint64) uint64)(unsafe.Pointer(&fv))
}

func main() {
	n := flag.Uint64("n", 8_000_000_000, "the countdown's iterations")
	flag.Parse()
	mode := flag.Arg(0)
	loop := goLoop
	switch mode {
	case "native":
		loop = nativeLoop()
	case "go":
	default:
		fmt.Fprintln(os.Stderr, "usage: nativeprobe [-n ITERATIONS] native|go")
		os.Exit(2)
	}
	if runtime.GOMAXPROCS(0) < 2 {
		runtime.GOMAXPROCS(2)
	}
	var done atomic.Bool
	var loopStart, loopEnd time.Time
	started := make(chan struct{})
	go func() {
		loopStart = time.Now()
		close(started)
		result = loop(*n)
		loopEnd = time.Now()
		done.Store(true)
	}()
	<-started
	// a third goroutine ticks every millisecond: its longest gap is how long the whole program stood still
	var maxGap atomic.Int64
	go func() {
		last := time.Now()
		for !done.Load() {
			time.Sleep(time.Millisecond)
			now := time.Now()
			if g := int64(now.Sub(last)); g > maxGap.Load() {
				maxGap.Store(g)
			}
			last = now
		}
	}()
	time.Sleep(20 * time.Millisecond)
	var gcs []time.Duration
	for !done.Load() {
		sink = make([]byte, 1<<20)
		t := time.Now()
		runtime.GC()
		gcs = append(gcs, time.Since(t))
		time.Sleep(20 * time.Millisecond)
	}
	var max, total time.Duration
	for _, d := range gcs {
		total += d
		if d > max {
			max = d
		}
	}
	fmt.Printf("%s: loop %d iterations, %.3f s; %d GCs during it, the longest %.3f s, in all %.3f s; a 1 ms ticker's longest gap %.3f s\n",
		mode, *n, loopEnd.Sub(loopStart).Seconds(), len(gcs), max.Seconds(), total.Seconds(), time.Duration(maxGap.Load()).Seconds())
}
