/* An asm statement given a truth value: a comparison, `!`, `&&` and `||` are C's int, which a register takes; Rust's bool is one no register does. The texts are
   empty, each value tied to the output's register, so that any machine's gcc gives the same answers. Judged against gcc's object of this file, linked with
   object-asm-bool.main.c (doc/core/SPEC.md §15.18). Arbace's own, EPL-1.0. */
/* c2r-no-text: : bool = */
/* c2r-mutant: asm-bool */
int below(int a, int b) { int r; __asm__ ("" : "=r" (r) : "0" (a < b)); return r; }
int none(int a) { int r; __asm__ ("" : "=r" (r) : "0" (!a)); return r; }
int both(int n, int b) { int r; __asm__ ("" : "=r" (r) : "0" (--n > 0 && b)); return r * 10 + n; }
long either(int a, int b) { long r; __asm__ ("" : "=r" (r) : "0" ((long)(a || b))); return r; }
/* read alone, beside a result; hidden and stepped */
int beside(int a, int b) { int r = a; __asm__ ("" : "+r" (r) : "r" (a == b), "r" (a != b)); return r; }
int stepped(int a, int b) { int r = a > b; __asm__ ("" : "+r" (r)); return ++r; }
/* a _Bool is one byte */
_Bool kept(_Bool k, int a) { _Bool r; __asm__ ("" : "=r" (r) : "0" ((_Bool)(k && a > 1))); return r; }
/* a conditional's value, its arms two comparisons; an asm goto's, which falls here */
int chosen(int k, int a) { int r; __asm__ ("" : "=r" (r) : "0" (k ? a > 1 : a < 1)); return r; }
int passed(int n) { __asm__ goto ("" : : "r" (--n > 0) : : out); return n; out: return -1; }
