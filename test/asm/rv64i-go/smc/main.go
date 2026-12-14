// rv64i's Go program (queue 303): code written at run time, run, rewritten and run again, as a JIT does; rv64i's decoded
// instructions (rv64i's per-page cache, its word checked at every fetch, the page's bytes kept while the address space's Gen is
// unchanged) must follow every change: the same word rewritten between calls, code that rewrites its own next instruction, a page
// unmapped and mapped again at its address, a page made writable and executable again, and a page that maps a file over itself
// with a system call it makes (ecall) and runs on in the new mapping. Each run's result printed; the M2's run is the reference.
package main

import (
	"fmt"
	"os"
	"syscall"
)

// call runs the code at addr with a0 and a1 (call_riscv64.s): its a0
func call(addr, a0, a1 uintptr) uint64

// sync makes the bytes written as data visible to instruction fetch (fence, fence.i)
func sync(addr, n uintptr)

const (
	ret   = 0x00008067 // jalr x0, 0(ra)
	movz0 = 0x00000513 // addi a0, x0, imm: | imm<<20
	page  = 4096
)

func movz(imm uint32) uint32 { return movz0 | imm<<20 }

func put(b []byte, off int, words ...uint32) {
	for i, w := range words {
		o := off + 4*i
		b[o], b[o+1], b[o+2], b[o+3] = byte(w), byte(w>>8), byte(w>>16), byte(w>>24)
	}
}

func mapRWX(addr uintptr, fixed bool) []byte {
	flags := uintptr(syscall.MAP_PRIVATE | syscall.MAP_ANON)
	if fixed {
		flags |= syscall.MAP_FIXED
	}
	r, _, e := syscall.Syscall6(syscall.SYS_MMAP, addr, page, syscall.PROT_READ|syscall.PROT_WRITE|syscall.PROT_EXEC, flags, ^uintptr(0), 0)
	if e != 0 {
		fmt.Println("mmap:", e)
		os.Exit(1)
	}
	return unsafeBytes(r)
}

func main() {
	b := mapRWX(0, false)
	a := addrOf(b)
	run := func(what string, a0, a1 uintptr) {
		sync(a, page)
		fmt.Printf("%s: %d\n", what, call(a, a0, a1))
	}
	// 1. written and run, then the same word rewritten and run again
	put(b, 0, movz(1), ret)
	run("written", 0, 0)
	put(b, 0, movz(2))
	run("rewritten", 0, 0)
	// 2. code that rewrites its own next instruction (its immediate one more each run) and runs it
	// auipc t0, 0; lw t1, 28(t0); lui t2, 0x100; add t1, t1, t2; sw t1, 28(t0); fence; fence.i; li a0, 3; ret
	put(b, 0, 0x00000297, 0x01c2a303, 0x001003b7, 0x00730333, 0x0062ae23, 0x0ff0000f, 0x0000100f, movz(3), ret)
	for i := 0; i < 3; i++ {
		run("self-modified", 0, 0)
	}
	// 3. unmapped, mapped again at its address (MAP_FIXED), other code written
	if _, _, e := syscall.Syscall(syscall.SYS_MUNMAP, a, page, 0); e != 0 {
		fmt.Println("munmap:", e)
		os.Exit(1)
	}
	b = mapRWX(a, true)
	put(b, 0, movz(7), ret)
	run("mapped again", 0, 0)
	// 4. made writable only, rewritten, made executable again
	if err := syscall.Mprotect(b, syscall.PROT_READ|syscall.PROT_WRITE); err != nil {
		fmt.Println("mprotect:", err)
		os.Exit(1)
	}
	put(b, 0, movz(8))
	if err := syscall.Mprotect(b, syscall.PROT_READ|syscall.PROT_WRITE|syscall.PROT_EXEC); err != nil {
		fmt.Println("mprotect:", err)
		os.Exit(1)
	}
	run("protected again", 0, 0)
	// 5. a file mapped over the running page by the code itself (mmap(a0, 4096, RWX, MAP_PRIVATE|MAP_FIXED, a1, 0)): the
	// instruction after the svc is the file's (li a0, 9), not the page's (10)
	// mv a4, a1; lui a1, 1; li a2, 7; li a3, 0x12; li a5, 0; li a7, 222 (SYS_mmap); ecall
	code := []uint32{0x00058713, 0x000015b7, 0x00700613, 0x01200693, 0x00000793, 0x0de00893, 0x00000073}
	put(b, 0, code...)
	put(b, 4*len(code), movz(10), ret)
	f := make([]byte, page)
	copy(f, b)
	put(f, 4*len(code), movz(9))
	if err := os.WriteFile("code.bin", f, 0o644); err != nil {
		fmt.Println(err)
		os.Exit(1)
	}
	fd, err := syscall.Open("code.bin", syscall.O_RDONLY, 0)
	if err != nil {
		fmt.Println(err)
		os.Exit(1)
	}
	os.Remove("code.bin")
	run("mapped over itself", a, uintptr(fd))
	syscall.Close(fd)
	fmt.Println("done.")
}
