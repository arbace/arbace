/* An early clobber written after its letter, `"=r&"`, which gcc takes wherever it stands (doc/core/SPEC.md §15.32; c2r-constraints-1230). Dropped, the output
   may have the input's register: here the input is a call's result, in rax, where the function's own result goes too. Judged against gcc's object of this
   file, linked with object-asm-early.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: movq $1, {o0:r}", "addq {o1:r}, {o0:r}", o0 = out(reg) */
/* c2r-text: out("rcx") */
/* c2r-text: {o0:r}", o0 = lateout(reg) */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-early-lead */
long given(long);
long after(long a) { long v = given(a), o; __asm__("movq $1, %0\n\taddq %1, %0" : "=r&"(o) : "r"(v)); return o; }
long before(long a) { long v = given(a), o; __asm__("movq $3, %0\n\taddq %1, %0" : "=&r"(o) : "r"(v)); return o; }
long fixed(long a) { long v = given(a), o; __asm__("movq $5, %%rcx\n\taddq %1, %%rcx" : "=c&"(o) : "r"(v)); return o; }
long both(long a) { long v = given(a), o, p; __asm__("movq $1, %0\n\tmovq $2, %1\n\taddq %2, %0\n\taddq %2, %1" : "=r&"(o), "=r&"(p) : "r"(v)); return o * 1000 + p; }
long none(long a) { long v = given(a), o; __asm__("leaq 7(%1), %0" : "=r"(o) : "r"(v)); return o; }
