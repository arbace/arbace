/* The return address (doc/core/SPEC.md §15.36): `__builtin_return_address(0)` is the address the function returns to, and in an inline
   function that of the function it is inlined into, through one or two of them. Arguments that leave a register
   for it and arguments that take all six, on the stack too, a structure returned in memory, a section, a va_list, an inline function called by its address, an inline function that
   holds assembly, a function of the unit's own that is never inlined.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: ra-own */
/* c2r-mutant: ra-reg */
typedef __builtin_va_list args;
struct one { unsigned long v; };
struct pair { long a; int b; };
struct wide { long a[4]; void *from; };
extern void note(void *from);

void *none(void) { return __builtin_return_address(0); }
void *first(int a) { return a == 7 ? __builtin_return_address(0) : 0; }
void *fifth(long a, char b, void *c, struct one d, unsigned e, double f) {
  return a == 1 && b == 2 && !c && d.v == 4 && e == 5 && f == 0.5 ? __builtin_return_address(0) : 0;
}
void *paired(struct pair p, long q) { return p.a == 1 && p.b == 2 && q == 3 ? __builtin_return_address(0) : 0; }
struct wide memory(struct one d) { struct wide w = { { (long)d.v }, __builtin_return_address(0) }; return w; }
/* all six registers taken; then one word and two on the stack, and a structure there before the others */
void *sixth(int a, int b, int c, int d, int e, int f) { return a == 1 && f == 6 ? __builtin_return_address(0) : 0; }
void *seventh(int a, int b, int c, int d, int e, int f, signed char g) { return a == 1 && f == 6 && g == -7 ? __builtin_return_address(0) : 0; }
void *eighth(int a, int b, int c, int d, int e, int f, int g, char *h) { *h = 8; return a == 1 && f == 6 && g == 7 ? __builtin_return_address(0) : 0; }
struct wide stacked(struct wide in, int a, int b, int c, int d, int e, int f) {
  struct wide w = { { in.a[0] + a, in.a[1] + b, in.a[2] + c, in.a[3] + d + e + f }, __builtin_return_address(0) }; return w;
}
void *before(struct wide in, int a) { return in.a[0] == 10 && in.a[3] == 40 && a == 1 ? __builtin_return_address(0) : 0; }
void nothing(void) { note(__builtin_return_address(0)); }
void *listed(const char *f, args ap) { int n = __builtin_va_arg(ap, int); return *f == 'x' && n == 9 ? __builtin_return_address(0) : 0; }
/* used twice and in a branch: one value */
int twice(int a) { void *p = __builtin_return_address(0); if (a) note(p); return p == __builtin_return_address(0); }

static inline unsigned long helper(int k) { return (unsigned long)__builtin_return_address(0) + k; }
static inline __attribute__((always_inline)) unsigned long nested(int k) { return helper(k) + 1; }
__attribute__((section(".init.text"), noinline, cold)) unsigned long placed(int k) { return nested(k) - helper(1) + helper(0) - k; }
/* one that asks for nothing itself (each of these does something after the call, or the call is a jump and the callee's own address
   the caller's: a mutant right by luck) */
unsigned long through(void) { unsigned long p = nested(-1); note((void *)p); return p; }

static __attribute__((noinline)) void *own(void) { return __builtin_return_address(0); }
void *calls(void) { void *p = own(); note(p); return p; }

static inline void *both(void) { return __builtin_return_address(0); }
void *(*pointer(void))(void) { return both; }
void *direct(void) { void *p = both(); note(p); return p; }

/* an inline function with assembly: its return address still that of the function it stands in */
static inline __attribute__((always_inline)) void *held(int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "r"(k)); return r == k ? __builtin_return_address(0) : 0; }
void *holds(int k) { void *p = held(k); note(p); return p; }
