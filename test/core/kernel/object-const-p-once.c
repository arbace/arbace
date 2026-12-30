/* object-const-p-twice.c's other side: __builtin_constant_p is asked more than once in each function here, and no number has two answers in the Rust's text, so no place is named (doc/core/SPEC.md §15.56). `alike` asks its own local twice, 0 both times. In `away` the call that would hand the number on stands in the arm the 0
   leaves out. `other` hands another number on than it asks of, `running` one that nobody knows. `through` hands its own on through a function that asks its parameter and hands it on, 1 each time. `hidden` asks of a copy that an empty asm statement passes through itself, so that the compiler won't know the number: c2r has none for it either.
   `unsaid` and `none` ask of the size of an object that nobody knows, a number that says so, which is not theirs to tell.
   The arms of each do the same, so the runs agree. Under the mutant a call is taken to hand on whichever number is asked. Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-twice: none */
/* c2r-mutant: twice-any */
/* c2r-mutant: twice-unsaid */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
extern int by_hand(long n);
ALWAYS int slow(long n) { return KNOWN(n) ? n + 4 : by_hand(n); }
ALWAYS int passes(long n) { if (KNOWN(n) && n > 90) return 0; return slow(n); }
int alike(void) { long k = 3; if (KNOWN(k)) return k + 4; return KNOWN(k) ? 0 : by_hand(k); }
int away(void) { long k = 5; if (KNOWN(k)) return slow(k); return by_hand(k); }
int other(void) { long k = 3, m = 6; if (KNOWN(k)) return m + 4; return slow(m); }
int running(int n) { long k = n; if (KNOWN(k)) return n + 4; return slow(k); }
int through(void) { long k = 7; return passes(k); }
int hidden(void) { long k = 8, n = k; int r = slow(k); if (KNOWN(n)) return r + n + 4; __asm__("" : "+r"(n)); return r + by_hand(n); }
int unsaid(char *p) { unsigned long n = __builtin_object_size(p, 0); if (KNOWN(n)) return n + 4; return slow(n); }
int none(char *p) { unsigned long n = __builtin_object_size(p, 2); if (KNOWN(n)) return n + 4; return slow(n); }
