/* K3 (doc/core/SPEC.md §15.50): functions that are entered, left or keep registers as no function of Rust's: each refused by name, where
   their attributes were read past. The mutant prints them, and object-conv.main.c's assembly sees each one's fault. Judged by core-kernel c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: keeps: the function keeps: its attribute no_caller_saved_registers */
/* c2r-refused: gate: the function gate: its attribute interrupt */
/* c2r-refused: cleared: the function cleared: its attribute zero_call_used_regs */
/* c2r-refused: general: the function general: its attribute target("general-regs-only") */
/* c2r-refused: loose: the function loose: its attribute force_align_arg_pointer */
/* c2r-refused: bare: the function bare: its attribute naked */
/* c2r-refused: again: come_back, a function of attribute returns_twice */
/* c2r-refused: caller: a function of attribute no_callee_saved_registers */
/* c2r-mutant: conv-attrs */
#define A(...) __attribute__((__VA_ARGS__))
struct frame;
struct four { unsigned long w[4]; };
extern volatile int seen;
extern int bump(int);
extern int come_back(void) A(returns_twice);
extern void go_back(int) A(noreturn);
extern void trample(void) A(no_callee_saved_registers);
extern void look(void *);

/* its caller finds every register but the flags as it left it */
A(no_caller_saved_registers, target("general-regs-only")) void keeps(int a) { seen = bump(a) + bump(a + 1); }
/* left by iretq, every register kept */
A(interrupt, target("general-regs-only")) void gate(struct frame *f) { seen += 100; }
/* the registers a call may change are 0 when it returns */
A(zero_call_used_regs("all-gpr")) int cleared(int a) { return a + 1; }
/* no register but the general ones: a copy through xmm0 would show */
A(target("general-regs-only")) void general(struct four *to, const struct four *from) { *to = *from; }
/* entered with a stack aligned to 8 only */
A(force_align_arg_pointer) void loose(void) { _Alignas(16) unsigned long at[2] = { 1, 2 }; look(at); }
/* no entry and no exit but its text's: its one argument is where the caller put it, 8 bytes above the stack pointer */
A(naked) void bare(void) { asm volatile("movq 8(%%rsp), %%rax\n\tret" : : : "rax"); }
/* nine numbers that outlive the first return, more than the registers that do; what the way back computes may not take their places */
int again(int a)
{
	int b = bump(a), c = bump(b), d = bump(c), e = bump(d), f = bump(e), g = bump(f), h = bump(g), i = bump(h), r = come_back();
	if (r < 3) {
		int j = bump(r), k = bump(j), l = bump(k), m = bump(l), n = bump(m), o = bump(n), p = bump(o), q = bump(p);
		seen = (j ^ k) + (l ^ m) * 3 + (n ^ o) * 5 + (p ^ q) * 7;
		go_back(bump(r));
	}
	return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + r * 1000;
}
/* (no value of its own over the call: gcc 15.2.0 at -O1 kept one in a register that trample changes, against its own words) */
void caller(void) { trample(); }
