// a64i's Go program (rv64i's test/asm/rv64i-go/allthreads, the same source: RV7, the Linux layer's fixes, review 612 F2): syscall.AllThreadsSyscall with idle threads. Go runs the call on
// its own thread, then sends signal 33 to every other M by tgkill and waits until each has run it in its handler; an idle M waits in
// FUTEX_WAIT with no timeout, which the signal interrupts on Linux. Before the fix the signal waited for the wait's end, which never
// came: the caller spun in sched_yield forever.
package main

import (
	"fmt"
	"os"
	"runtime"
	"sync"
	"syscall"
	"time"
)

func main() {
	runtime.GOMAXPROCS(4)
	var ready sync.WaitGroup
	stop := make(chan struct{})
	for i := 0; i < 4; i++ {
		ready.Add(1)
		go func() {
			runtime.LockOSThread()
			ready.Done()
			<-stop
		}()
	}
	ready.Wait()
	time.Sleep(100 * time.Millisecond)
	for _, call := range []struct {
		name string
		nr   uintptr
		want int
	}{{"getpid", syscall.SYS_GETPID, os.Getpid()}, {"getppid", syscall.SYS_GETPPID, os.Getppid()}} {
		r1, _, err := syscall.AllThreadsSyscall(call.nr, 0, 0, 0)
		fmt.Println("AllThreadsSyscall", call.name+":", int(r1) == call.want, err == 0)
	}
	close(stop)
	fmt.Println("done")
}
