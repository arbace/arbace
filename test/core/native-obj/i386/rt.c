/* Our own writing (k16-1227): the start and the system calls of an i386 program of the fixtures' (int $0x80, which an x86-64 Linux host runs), under
 * the library of ../a64/rt.c, which names a call by arm64's number. */
long sys(long n, long a, long b, long c)
{
	long r;
	__asm__ volatile("int $0x80" : "=a"(r) : "0"(n == 64 ? 4L : 252L), "b"(a), "c"(b), "d"(c) : "memory", "cc");
	return r;
}
__asm__(".text\n.globl _start\n_start: xorl %ebp, %ebp\nandl $-16, %esp\ncall start_c\n");
