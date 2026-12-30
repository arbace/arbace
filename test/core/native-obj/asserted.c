/* Our own writing (the Mac's case, native-switch-lost): what stands behind a condition that asks whether a parameter is a constant. By gcc -O0's answer, 0, the
 * ending it guards is final and what follows no run gets to; a call that gives a constant has 1 there, and what follows is the answer.
 * Where nothing asserts, either answer is right, and both ways give one value.
 * nobj-no-undef: wrong
 * nobj-mutant: dead-asked
 * nobj-mutant: asm-unreachable
 */
extern void wrong(void) __attribute__((noreturn, error("not a constant")));
#define IN static inline __attribute__((always_inline))
/* the ending a call that does not return, and a switch behind it, an if, a return alone, a loop */
IN int days(const unsigned month) { do { if (!__builtin_constant_p(month)) wrong(); } while (0); switch (month) { case 2: return 28; case 4: case 6: case 9: case 11: return 30; } return 31; }
int no_return(int k) { return (days(2) * 100 + days(9)) * 100 + days(12) + k; }
IN int if_behind(const unsigned n) { if (!__builtin_constant_p(n)) wrong(); if (n == 36) return 0; return 1 + n; }
int an_if(int k) { return if_behind(3) * 100 + if_behind(36) + k; }
IN int loop_behind(const unsigned n, int k) { if (!__builtin_constant_p(n)) wrong(); int s = k; for (unsigned i = 0; i < n; i++) s = s * 3 + i; return s; }
int a_loop(int k) { return loop_behind(4, k) + loop_behind(2, k); }
/* a return, a goto, an unreachable place */
IN int early(const int n, int k) { if (n > 90) wrong(); if (!__builtin_constant_p(n)) return n == 5 ? k + 50 : n == 6 ? k + 60 : k; switch (n) { case 5: return k + 50; case 6: return k + 60; } return k; }
int a_return(int k) { return early(5, k) * 10000 + early(6, k) * 100 + early(7, k); }
IN int jumps(const int n, int k) { if (n > 90) wrong(); if (!__builtin_constant_p(n)) goto out; switch (n) { case 5: k += 50; break; default: k += 7; } return k; out: return n == 5 ? k + 50 : k + 7; }
int a_goto(int k) { return jumps(5, k) * 100 + jumps(8, k); }
IN int never(const int n, int k) { if (!__builtin_constant_p(n)) __builtin_unreachable(); switch (n) { case 5: return k * 5; } return k * 2; }
int unreachable(int k) { return never(5, k) * 100 + never(1, k); }
/* a loop left or gone on with */
IN int turns(const int n, int k) { if (n > 90) wrong(); int s = 0; for (int i = 0; i < 4; i++) { if (!__builtin_constant_p(n)) { s += n == 5 ? k : i; continue; } switch (n) { case 5: s += k; break; default: s += i; } } return s; }
int a_continue(int k) { return turns(5, k) * 100 + turns(1, k); }
IN int leaves(const int n, int k) { if (n > 90) wrong(); int s = 1; while (k-- > 0) { if (!__builtin_constant_p(n)) { s += n == 5 ? k * (k + 1) / 2 : 2 * (k + 1); break; } switch (n) { case 5: s += k; break; default: s += 2; } } return s; }
int a_break(int k) { return leaves(5, k) * 100 + leaves(1, k); }
IN int waits(const int n, int k) { if (n > 90) wrong(); while (!__builtin_constant_p(n)) { if (n == 5) return k + 5; return k + 1; } switch (n) { case 5: return k + 5; } return k + 1; }
int a_loop_for_ever(int k) { return waits(5, k) * 100 + waits(1, k); }
/* a statement expression's end, the parts of a conjunction, the arms of a condition, a switch over the answer itself */
IN int inside(const int n, int k) { if (n > 90) wrong(); int r = ({ if (!__builtin_constant_p(n)) return n == 5 ? k * 2 + 2 : 20; int t = 0; switch (n) { case 5: t = k; break; default: t = 9; } t + 1; }); return r * 2; }
int an_expression(int k) { return inside(5, k) * 100 + inside(1, k); }
IN int parts(const int n, int k) { if (!__builtin_constant_p(n) || n > 40) wrong(); switch (n) { case 5: return k + 3; } return k + 4; }
int a_part(int k) { return parts(5, k) * 100 + parts(1, k); }
IN int arms(const int n, int k) { if (n > 90) wrong(); int r = __builtin_constant_p(n) ? k + n : n + k; switch (n) { case 5: r += 1; } return r; }
int an_arm(int k) { return arms(5, k) * 100 + arms(1, k); }
IN int which(const int n, int k) { if (n > 90) wrong(); switch (__builtin_constant_p(n)) { case 0: return n == 5 ? k + 6 : k + 8; } switch (n) { case 5: return k + 6; } return k + 8; }
int a_switch(int k) { return which(5, k) * 100 + which(1, k); }
IN int otherwise(const int n, int k) { if (n > 90) wrong(); if (__builtin_constant_p(n)) k += 2; else return n == 5 ? k + 8 : k + 10; switch (n) { case 5: return k + 6; } return k + 8; }
int an_else(int k) { return otherwise(5, k) * 100 + otherwise(1, k); }
/* how many bytes stand behind a pointer: unknown at -O0 */
IN int sized(const void *p, const int n, int k) { if (n > 90) wrong(); if (__builtin_object_size(p, 0) == (unsigned long)-1) return n == 5 ? k + 5 : k + 24; switch (n) { case 5: return k + 5; } return k + (int)__builtin_object_size(p, 0); }
int a_size(int k) { char here[24]; __asm__ volatile("" : : "r"(here) : "memory"); return sized(here, 5, k) * 100 + sized(here, 1, k); }
/* the answer by way of a local, of a function, in a chain */
IN int held(const int n, int k) { int is = !__builtin_constant_p(n); if (is) wrong(); switch (n) { case 5: return k + 1; } return k + 2; }
int by_a_local(int k) { return held(5, k) * 100 + held(1, k); }
IN _Bool known(const int n) { return __builtin_constant_p(n); }
IN int told(const int n, int k) { if (!known(n)) wrong(); switch (n) { case 5: return k + 1; } return k + 2; }
int by_a_function(int k) { return told(5, k) * 100 + told(1, k); }
IN int chain(const int n, int k) { if (n > 90) wrong(); else if (__builtin_constant_p(n) && n > 3) k += 3; else return n == 5 ? k + 4 : n > 3 ? k + 5 : k; switch (n) { case 5: return k + 1; } return k + 2; }
int in_a_chain(int k) { return (chain(5, k) * 100 + chain(9, k)) * 100 + chain(1, k); }
/* a local's constant, in a function that is no copy for a call */
int by_its_own(int k) { int n = 5; if (!__builtin_constant_p(n)) __builtin_unreachable(); return k * n; }
