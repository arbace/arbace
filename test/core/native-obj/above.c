/* Our own writing (knative-1226): the return address asked in functions always laid into their callers: the caller's own, one level up or two, and the frame it stands above.
 * nobj-mutant: caller-own
 */
#define ALWAYS static inline __attribute__((__always_inline__))
#define APART __attribute__((noinline))
extern void note(const char *, const void *), own(const char *, const void *);
ALWAYS void one(const char *s) { note(s, __builtin_return_address(0)); }
ALWAYS const void *low(int k) { return k ? __builtin_return_address(0) : 0; }
ALWAYS const void *mid(int k) { const void *p = low(k); return (const char *) p + (k - 1); }
ALWAYS int under(void) { return *(const void **) ((char *) __builtin_frame_address(0) + 8) == __builtin_return_address(0); }
ALWAYS void *low_frame(void) { return __builtin_frame_address(0); }
ALWAYS void *under_mid(void) { return __builtin_frame_address(0); }
ALWAYS void *mid_frame(void) { return under_mid(); }
APART int d(int x) { return under() + (__builtin_frame_address(0) == low_frame()) * 2 + x * 10; }
APART int e(int x) { return (__builtin_frame_address(0) == mid_frame()) + d(x) * 10; }
APART int a(int x) { own("a", __builtin_return_address(0)); one("a"); return x + 1; }
APART int b(int x) { own("b", __builtin_return_address(0)); one("b"); return a(x) * 2; }
APART int c(int x) { own("c", __builtin_return_address(0)); note("c", mid(1)); return b(x) + 1; }
