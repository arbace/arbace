// a64i's Go program (rv64i's test/asm/rv64i-go/sigwait, the same source: RV7, the Linux layer's fixes, review 612 F2): a signal sent by tgkill to a thread blocked in a wait. On Linux
// the handler runs at once: nanosleep, clock_nanosleep, a timed FUTEX_WAIT and epoll_pwait fail with EINTR whatever SA_RESTART says
// (Go's handlers have it), and an untimed FUTEX_WAIT is restarted after the handler (SA_RESTART), returning only at its wake.
// Before the fix the signal waited for the wait's end: no EINTR, and the untimed wait's handler ran only after its wake.
package main

import (
	"fmt"
	"os"
	"os/signal"
	"runtime"
	"sync/atomic"
	"syscall"
	"time"
	"unsafe"
)

var sigs = make(chan os.Signal, 8)

func errName(e syscall.Errno) string {
	switch e {
	case 0:
		return "none"
	case syscall.EINTR:
		return "EINTR"
	case syscall.ETIMEDOUT:
		return "ETIMEDOUT"
	case syscall.EAGAIN:
		return "EAGAIN"
	}
	return fmt.Sprint(int(e))
}

// waitOn runs wait on a thread of its own, sends SIGUSR1 to that thread 200 ms in, and reports the wait's error, whether it ended
// before 2 s (the wait is 3 s), and whether the handler ran (os/signal's channel) within 2 s of the signal
func waitOn(name string, wait func() syscall.Errno) {
	tid, res := make(chan int), make(chan string)
	go func() {
		runtime.LockOSThread()
		tid <- syscall.Gettid()
		t0 := time.Now()
		e := wait()
		res <- fmt.Sprintf("%s: err=%s early=%v", name, errName(e), time.Since(t0) < 2*time.Second)
	}()
	t := <-tid
	time.Sleep(200 * time.Millisecond)
	syscall.Tgkill(os.Getpid(), t, syscall.SIGUSR1)
	fmt.Println(<-res)
	select {
	case <-sigs:
		fmt.Println(name + ": handled")
	case <-time.After(2 * time.Second):
		fmt.Println(name + ": not handled")
	}
}

func main() {
	signal.Notify(sigs, syscall.SIGUSR1)
	three := syscall.Timespec{Sec: 3}
	waitOn("nanosleep", func() syscall.Errno {
		var rem syscall.Timespec
		err := syscall.Nanosleep(&three, &rem)
		if err != nil && rem.Sec+rem.Nsec == 0 {
			return 999 // EINTR with no time remaining
		}
		if err != nil {
			return err.(syscall.Errno)
		}
		return 0
	})
	waitOn("clock_nanosleep", func() syscall.Errno {
		var rem syscall.Timespec
		_, _, e := syscall.Syscall6(syscall.SYS_CLOCK_NANOSLEEP, 1, 0, uintptr(unsafe.Pointer(&three)), uintptr(unsafe.Pointer(&rem)), 0, 0)
		if e != 0 && rem.Sec+rem.Nsec == 0 {
			return 999
		}
		return e
	})
	var word uint32
	waitOn("futex-wait-timed", func() syscall.Errno {
		_, _, e := syscall.Syscall6(syscall.SYS_FUTEX, uintptr(unsafe.Pointer(&word)), 128, 0, uintptr(unsafe.Pointer(&three)), 0, 0)
		return e
	})
	waitOn("epoll_pwait", func() syscall.Errno {
		ep, err := syscall.EpollCreate1(0)
		if err != nil {
			return err.(syscall.Errno)
		}
		defer syscall.Close(ep)
		_, err = syscall.EpollWait(ep, make([]syscall.EpollEvent, 4), 3000)
		if err != nil {
			return err.(syscall.Errno)
		}
		return 0
	})

	// the untimed wait: restarted after its handler (SA_RESTART), it returns only once woken
	var w2, woke uint32
	tid, res := make(chan int), make(chan string)
	go func() {
		runtime.LockOSThread()
		tid <- syscall.Gettid()
		_, _, e := syscall.Syscall6(syscall.SYS_FUTEX, uintptr(unsafe.Pointer(&w2)), 128, 0, 0, 0, 0)
		res <- fmt.Sprintf("futex-wait: returned after its wake=%v err-is-none-or-EAGAIN=%v", atomic.LoadUint32(&woke) == 1, e == 0 || e == syscall.EAGAIN)
	}()
	t := <-tid
	time.Sleep(200 * time.Millisecond)
	syscall.Tgkill(os.Getpid(), t, syscall.SIGUSR1)
	select {
	case <-sigs:
		fmt.Println("futex-wait: handled while it waits")
	case <-time.After(2 * time.Second):
		fmt.Println("futex-wait: not handled while it waits")
	}
	atomic.StoreUint32(&woke, 1)
	atomic.StoreUint32(&w2, 1)
	for {
		r, _, _ := syscall.Syscall6(syscall.SYS_FUTEX, uintptr(unsafe.Pointer(&w2)), 129, 1, 0, 0, 0)
		if r == 1 {
			break
		}
		select {
		case s := <-res:
			fmt.Println(s)
			return
		default:
		}
		time.Sleep(10 * time.Millisecond)
	}
	fmt.Println(<-res)
}
