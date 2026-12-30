/* A function that never returns as an asm statement's symbol (doc/core/SPEC.md §15.32): in Rust its address is had through a local, and the
   statement names the function, never that local. One of the unit's own, one of another's, one cast. Judged against gcc's object of this
   file, linked with object-asm-never.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-pie */
/* c2r-text: sym stop_there */
/* c2r-text: sym stop_here */
/* c2r-no-text: sym c2r_x */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-never */
extern __attribute__((__noreturn__)) void stop_there(int code);
extern void leave(int code);

__attribute__((__noreturn__)) void stop_here(int code) { leave(code + 1); for (;;) ; }

void *there(void)
{
	void *p;
	__asm__("leaq %c[fn](%%rip), %[p]" : [p] "=r"(p) : [fn] "i"(stop_there));
	return p;
}

void *here(void)
{
	void *p;
	__asm__("leaq %c[fn](%%rip), %[p]" : [p] "=r"(p) : [fn] "i"(stop_here));
	return p;
}

void *cast(void)
{
	void *p;
	__asm__("leaq %c[fn](%%rip), %[p]" : [p] "=r"(p) : [fn] "i"((void *)stop_here));
	return p;
}

/* a statement that goes there itself: what follows it is reached by none */
void gone(int code)
{
	__asm__ __volatile__("andq $-16, %%rsp\n\tcall %c0" : : "i"(stop_there), "D"(code) : "memory");
	__builtin_unreachable();
}
