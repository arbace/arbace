/* An asm immediate whose number hangs on whether a parameter or a local is known (doc/core/SPEC.md §15.56): gcc writes the constant's number where the
   function is inlined with one, the text's __builtin_constant_p, 0, gave another, with nothing said. The statement is gcc's, in the shim, its call a
   function there with the constant written in it. A const scalar's and a constant's own are Rust's asm!. Judged with object-const-p-imm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: imm-asks */
#define ALWAYS static inline __attribute__((__always_inline__))
static const int four = 4;
ALWAYS int number(int n) { int r; __asm__("movl %1, %0" : "=r"(r) : "i"(__builtin_constant_p(n) ? n : 77)); return r; }
ALWAYS int answer(int n) { int r; __asm__("movl %1, %0" : "=r"(r) : "i"(__builtin_constant_p(n) + 10)); return r; }
ALWAYS int beside(int n, int m) { int r; __asm__("movl %1, %0\n\taddl %2, %0" : "=&r"(r) : "i"(__builtin_constant_p(n) ? 1 : 2), "r"(m)); return r; }
int numbers(void) { return number(5) * 100 + number(6); }
int answers(void) { return answer(5); }
int besides(int m) { return beside(5, m); }
int a_local(void) { int k = 5, r; __asm__("movl %1, %0" : "=r"(r) : "i"(__builtin_constant_p(k) ? 1 : 2)); return r; }
int known(void) { int r; __asm__("movl %1, %0" : "=r"(r) : "i"(__builtin_constant_p(four) ? 3 : 4)); return r; }
int written(void) { int r; __asm__("movl %1, %0" : "=r"(r) : "i"(__builtin_constant_p(5) ? 3 : 4)); return r; }
