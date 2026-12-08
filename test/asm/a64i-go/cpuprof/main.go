// a64i's Go program (rv64i's test/asm/rv64i-go/cpuprof, the same source: RV7, the Linux layer's fixes, review 612 F3): runtime/pprof's CPU profile over a busy second and a half. Go's
// profiler arms timer_create(CLOCK_THREAD_CPUTIME_ID, SIGEV_THREAD_ID) on each M and setitimer(ITIMER_PROF) for the process, and
// records a sample at each SIGPROF. Before the fix both calls were ENOSYS (the table lacked them) and the profile came out empty.
package main

import (
	"bytes"
	"compress/gzip"
	"fmt"
	"io"
	"runtime/pprof"
	"time"
)

var sink int

// samples counts the profile's top-level field 2 (Profile.sample) in its protocol buffer
func samples(b []byte) int {
	zr, err := gzip.NewReader(bytes.NewReader(b))
	if err != nil {
		return -1
	}
	p, err := io.ReadAll(zr)
	if err != nil {
		return -1
	}
	varint := func() uint64 {
		var v uint64
		for s := uint(0); len(p) > 0; s += 7 {
			c := p[0]
			p = p[1:]
			v |= uint64(c&0x7f) << s
			if c < 0x80 {
				break
			}
		}
		return v
	}
	n := 0
	for len(p) > 0 {
		k := varint()
		switch k & 7 {
		case 0:
			varint()
		case 1:
			p = p[min(8, len(p)):]
		case 2:
			l := int(varint())
			p = p[min(l, len(p)):]
		case 5:
			p = p[min(4, len(p)):]
		default:
			return -1
		}
		if k>>3 == 2 {
			n++
		}
	}
	return n
}

func main() {
	var buf bytes.Buffer
	if err := pprof.StartCPUProfile(&buf); err != nil {
		panic(err)
	}
	t0 := time.Now()
	for time.Since(t0) < 1500*time.Millisecond {
		for i := 0; i < 100000; i++ {
			sink += i * i
		}
	}
	pprof.StopCPUProfile()
	fmt.Println("CPU profile has samples:", samples(buf.Bytes()) > 0)
}
