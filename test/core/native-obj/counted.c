/* Our own writing (khost-1226): the return address asked in always_inline functions of a unit whose functions are put in the place of their calls (--place): one that counts the
 * frames up to its caller keeps its own, and so does each one that is counted; the function they are laid into may go into another, whose return address it then is.
 * nobj-with: --place --small-frames
 * nobj-mutant: place-counted
 * nobj-mutant: place-variant
 * nobj-absent: goes_in
 */
#define ALWAYS static inline __attribute__((__always_inline__))
#define APART __attribute__((noinline))
extern void note(const void *), own(const void *);
extern int more(int);
ALWAYS void one(void) { note(__builtin_return_address(0)); }
ALWAYS const void *low(int k) { return k ? __builtin_return_address(0) : 0; }
ALWAYS const void *mid(int k) { const void *p = low(k); return (const char *) p + (k - 1); }
/* one between that a call's constant makes a function of its own */
ALWAYS const void *asked(int k) { __asm__("" : : "i"(k)); const void *p = low(1); return (const char *) p + (k - 6); }
static int goes_in(int x) { one(); return more(x) * 3; }
APART int a(int x) { own(__builtin_return_address(0)); one(); return more(x) + 1; }
APART int b(int x) { own(__builtin_return_address(0)); note(mid(1)); return a(x) + 1; }
APART int c(int x) { own(__builtin_return_address(0)); return goes_in(x) + b(x); }
APART int d(int x) { own(__builtin_return_address(0)); note(mid(1)); one(); return c(x) - 1; }
APART int e(int x) { own(__builtin_return_address(0)); note(asked(6)); return d(x) + 2; }
