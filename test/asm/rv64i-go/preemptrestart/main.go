// rv64i's Go program (RV9+): an asynchronous preemption that interrupts a thread whose a0 holds -ERESTARTSYS's value (-512). The
// handler's rt_sigreturn restores that a0; rv64i once took it for the return of an interrupted system call (its check read a7
// after the restore, the frame's, not rt_sigreturn's 139) and moved pc back 4 bytes, before asyncPreempt, with a0 clobbered: the
// thread then ran on with its stack 8 bytes off and jumped to data (divmod.go, one run in ten under load). spin's first argument,
// -512, is in a0 (x10, the first argument register of Go's riscv64 ABI) through its loop, which makes no call: sysmon preempts it
// every 10 ms while main's timer waits. Deterministic output: the spinner's sum and the number of rounds, whatever the preemptions.
package main

import (
	"fmt"
	"runtime"
	"sync/atomic"
	"time"
)

var stop atomic.Bool

//go:noinline
func spin(v int64, n *int64) int64 {
	s := int64(0)
	i := int64(0)
	for !stop.Load() {
		s += v ^ i
		i++
	}
	*n = i
	return s
}

func main() {
	runtime.GOMAXPROCS(1)
	rounds := 0
	for r := 0; r < 20; r++ {
		done := make(chan bool)
		var n int64
		var s int64
		stop.Store(false)
		go func() { s = spin(-512, &n); done <- true }()
		time.Sleep(30 * time.Millisecond) // the spinner runs until sysmon preempts it, and again
		stop.Store(true)
		<-done
		// the sum of (-512 ^ i) for i < n, computed again without preemption: the spinner's registers survived each one
		want := int64(0)
		for i := int64(0); i < n; i++ {
			want += -512 ^ i
		}
		if s != want || n == 0 {
			fmt.Println("round", r, "differs:", s, want, n)
			return
		}
		rounds++
	}
	fmt.Println("preempted spinners with -512 in a0:", rounds, "rounds, each sum equal")
}
