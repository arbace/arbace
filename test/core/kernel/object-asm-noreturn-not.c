/* What stands between an asm statement and `__builtin_unreachable()` and keeps the statement's end one that is reached (doc/core/SPEC.md §15.32): a
   cleanup its block runs, a loop that goes round again, a statement; each leaves the program here, so that a noreturn would lose it. And a
   statement with an output or a clobbered register, for which Rust has no noreturn. Judged against gcc's object of this file
   (object-asm-noreturn-not.main.c). Arbace's own, EPL-1.0. */
/* c2r-mutant: asm-noreturn-any */
extern int work(int);
extern void leave(int);
static inline void leaves(int *p) { leave(*p); }

int cleaned(int a)
{
	do {
		int v __attribute__((cleanup(leaves))) = a + 1;
		__asm__ __volatile__("nop" : : "r" (a));
	} while (0);
	__builtin_unreachable();
}
int again(int a)
{
	do {
		if (work(a) > 20) leave(a);
		a++;
		__asm__ __volatile__("nop" : : "r" (a));
	} while (a < 100);
	__builtin_unreachable();
}
int between(int a)
{
	__asm__ __volatile__("nop" : : "r" (a));
	leave(a + 2);
	__builtin_unreachable();
}
int output(int a)
{
	int r;
	__asm__ __volatile__("leal 1(%1), %0\n\tud2" : "=r" (r) : "r" (a));
	__builtin_unreachable();
}
int clobbers(int a)
{
	__asm__ __volatile__("movl %0, %%ecx\n\tud2" : : "r" (a) : "ecx");
	__builtin_unreachable();
}
