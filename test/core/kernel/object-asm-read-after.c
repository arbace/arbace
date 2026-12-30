/* an output without `&`, written before an input in memory is read (doc/core/SPEC.md §15.32, 3; kread2-1226). Where the memory is a local's, the
   function's own or a caller's it is inlined in, gcc's operand is an offset from the stack pointer, with no register the output could be given; ours
   has the address in a register, so the output is `out` where the template may read an input after the first statement that writes one. Each statement
   puts the decoy's address into its output first: if that were the input's register, the read would find the decoy's number. By a line, by a `;`, by a
   jump back to a line above, by a macro, by a register the template names itself. The helpers first and alone read before they write, and stay `lateout`.
   Judged against gcc's object of this file, linked with object-asm-read-after.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: "incq {o0:r}", o0 = lateout(reg) */
/* c2r-text: asm!("movq ({o1}), {o0:r}", o0 = lateout(reg) */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-read-after */
typedef unsigned long u64;
struct pair { u64 a, b; };
struct deep { long pad; struct pair p[3]; };
struct whole { u64 w[8]; };
u64 decoy = 1000000;
#define helper static inline __attribute__((always_inline)) u64
#define ADD(o, m) __asm__ volatile("leaq %1, %0\n\taddq %2, %0" : "=r"(o) : "m"(decoy), "m"(m))
#define DONE(o) ((o) - (u64)&decoy)

/* the function's own */
u64 local(u64 v) { u64 m = v, o; ADD(o, m); return DONE(o); }
u64 param(u64 v) { u64 o; ADD(o, v); return DONE(o); }
u64 member(u64 v) { struct deep d = { 1, { { v, v + 1 }, { v + 2, v + 3 } } }; u64 o; ADD(o, d.p[1].b); return DONE(o); }
u64 element(u64 v) { u64 m[4] = { v, v * 2, v * 3, v * 4 }, o; ADD(o, m[2]); return DONE(o); }
u64 cast(u64 v) { u64 m[8] = { v, 2 }, o; ADD(o, *(struct whole *)&m); return DONE(o); }
u64 literal(u64 v) { u64 o; ADD(o, ((struct pair){ 9, v }).b); return DONE(o); }
u64 two(u64 v) { u64 m = v, n = v * 5, o, q; __asm__ volatile("leaq %2, %0\n\tleaq %2, %1\n\taddq %3, %0\n\taddq %4, %1" : "=r"(o), "=r"(q) : "m"(decoy), "m"(m), "m"(n)); return DONE(o) * 1000 + DONE(q); }

/* a caller's */
helper line(const u64 *p) { u64 o; ADD(o, *p); return DONE(o); }
helper semi(const u64 *p) { u64 o; __asm__ volatile("leaq %1, %0; addq %2, %0" : "=r"(o) : "m"(decoy), "m"(*p)); return DONE(o); }
helper back(const u64 *p) { u64 o; __asm__ volatile("jmp 2f\n1:\taddq %2, %0\n\tjmp 3f\n2:\tleaq %1, %0\n\tjmp 1b\n3:" : "=r"(o) : "m"(decoy), "m"(*p)); return DONE(o); }
helper macro(const u64 *p) { u64 o; __asm__ volatile(".macro read_after_it\n\taddq %2, %0\n\t.endm\n\tleaq %1, %0\n\tread_after_it\n\t.purgem read_after_it" : "=r"(o) : "m"(decoy), "m"(*p)); return DONE(o); }
helper unnamed(const u64 *p) { u64 o; __asm__ volatile("leaq %1, %%rax\n\taddq %2, %%rax" : "=a"(o) : "m"(decoy), "m"(*p)); return DONE(o); }
helper first(const u64 *p) { u64 o; __asm__ volatile("movq %1, %0\n\tincq %0" : "=r"(o) : "m"(*p)); return o; }
helper alone(const u64 *p) { u64 o; __asm__ volatile("movq %1, %0" : "=r"(o) : "m"(*p)); return o; }

u64 by_line(u64 v) { u64 m = v; return line(&m); }
u64 by_semi(u64 v) { u64 m[2] = { v, v + 1 }; return semi(m + 1); }
u64 by_back(u64 v) { u64 m = v; return back(&m); }
u64 by_macro(u64 v) { u64 m = v; return macro(&m); }
u64 by_name(u64 v) { u64 m = v; return unnamed(&m); }
u64 by_param(u64 v) { return line(&v) * 100 + semi(&v); }
u64 read_first(u64 v) { u64 m = v; return first(&m) * 100 + alone(&m); }
