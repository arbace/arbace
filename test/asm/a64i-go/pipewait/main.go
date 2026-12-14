// a64i's Go program (rv64i's test/asm/rv64i-go/pipewait, the same source: RV7, the Linux layer's fixes, review 612 F1): a blocking read of a pipe and a blocking write into a full
// pipe while the other goroutines go on. Go's os registers a pipe with the netpoller, which refuses it (EPERM), and then reads and
// writes it blocking; on Linux one thread blocks and the others run. Before the fix crt's host read held the scheduler's baton:
// every other thread stopped and the program hung.
package main

import (
	"fmt"
	"os"
	"sync"
	"time"
)

func main() {
	r, w, err := os.Pipe()
	if err != nil {
		panic(err)
	}
	got := make(chan string)
	go func() {
		buf := make([]byte, 64)
		n, err := r.Read(buf)
		got <- fmt.Sprintf("reader: %q %v", buf[:n], err)
	}()
	// the reader blocks; the ticker goes on
	for i := 1; i <= 3; i++ {
		time.Sleep(50 * time.Millisecond)
		fmt.Println("ticker:", i)
	}
	fmt.Println("writer: writing")
	w.Write([]byte("hello"))
	fmt.Println(<-got)

	// a write of 1 MiB into a pipe nobody reads yet blocks its goroutine; the ticker goes on, then the reader drains it
	r2, w2, err := os.Pipe()
	if err != nil {
		panic(err)
	}
	var wg sync.WaitGroup
	wg.Add(1)
	go func() {
		defer wg.Done()
		n, err := w2.Write(make([]byte, 1<<20))
		fmt.Println("big write:", n, err)
		w2.Close()
	}()
	for i := 4; i <= 6; i++ {
		time.Sleep(50 * time.Millisecond)
		fmt.Println("ticker:", i)
	}
	total, buf := 0, make([]byte, 65536)
	for {
		n, err := r2.Read(buf)
		total += n
		if err != nil {
			break
		}
	}
	wg.Wait()
	fmt.Println("drained:", total)
}
