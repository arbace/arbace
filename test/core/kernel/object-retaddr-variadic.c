/* The return address of a function of variable arguments (doc/core/SPEC.md §15.36): c2r's entry lays the arguments out, makes the list and hands the address on
   beside it, so both are asked of each function here: the address after the harness's call, and every argument, from the integer registers, the floating
   ones and the stack. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-variadic.main.c.
   The refusals: object-retaddr-variadic-refused.c. Arbace's own, EPL-1.0. */
/* c2r-text: extern "C" fn tally(_: i64, _: *mut u8, _: ...) -> i64 */
/* c2r-text: c2r_ra: *mut u8, c2r_va: core::ffi::VaList) */
/* c2r-text: "test al, al", "je 3f", "movups xmmword ptr [rsp + 80], xmm0" */
/* c2r-opt: 2 */
/* c2r-mutant: ra-va-own */
/* c2r-mutant: ra-va-late */
/* c2r-mutant: ra-own */
typedef unsigned long word;
typedef __builtin_va_list list;
#define BACK() ((word)__builtin_return_address(0))
#define OPEN(l, last) __builtin_va_start(l, last)
#define NEXT(l, type) __builtin_va_arg(l, type)
#define SHUT(l) __builtin_va_end(l)
extern void stir(void);                               /* the harness's: spoils what a call may */
extern long weigh(const char *kinds, list l);         /* and one that reads a list */
extern word seen;                                     /* the address each function finds */
struct duo { long a, b; };
struct quad { long v[4]; };

/* one kind a letter: an int, a long, a double, what a pointer leads to */
static long one(char kind, list *l)
{
  switch (kind) {
  case 'i': return NEXT(*l, int);
  case 'l': return NEXT(*l, long);
  case 'd': return (long)(NEXT(*l, double) * 4);
  default: return *NEXT(*l, int *);
  }
}
long tally(long t, const char *kinds, ...) { list l; seen = BACK(); OPEN(l, kinds); stir(); for (; *kinds; kinds++) t = t * 3 + one(*kinds, &l); SHUT(l); return t; }
/* as many named ones as leave the two registers */
long most(int a, int b, int c, const char *kinds, ...) { list l; long w; seen = BACK(); OPEN(l, kinds); w = weigh(kinds, l); SHUT(l); return w + a + b + c; }
/* two named ones in floating registers */
long mixed(double x, const char *kinds, double y, ...) { list l; long w; OPEN(l, y); stir(); w = weigh(kinds, l); SHUT(l); seen = BACK(); return w + (long)(x * 8 - y * 2); }
/* a pair in two registers; the list read twice */
long paired(struct duo p, const char *kinds, ...)
{
  list l, m;
  long w;
  OPEN(l, kinds);
  __builtin_va_copy(m, l);
  w = weigh(kinds, l) * 5 + weigh(kinds, m) + p.a - p.b;
  SHUT(m); SHUT(l);
  seen = BACK();
  return w;
}
/* a result in memory, its hidden pointer in the first register */
struct quad spread(int n, ...) { struct quad q = { { n } }; list l; OPEN(l, n); stir(); for (int i = 1; i < 4; i++) q.v[i] = NEXT(l, long); SHUT(l); seen = BACK(); return q; }
/* the address asked by an inline function, which is part of this one */
static inline word near(void) { return BACK(); }
int through(int n, ...) { list l; int v; OPEN(l, n); v = NEXT(l, int); SHUT(l); stir(); seen = near(); return v + n; }
/* one of the unit's own, called in it: whether it is another than the caller's */
static __attribute__((noinline)) word apart(int n, ...) { list l; word w; OPEN(l, n); w = NEXT(l, word); SHUT(l); stir(); return BACK() + w; }
int not_mine(void) { word w = apart(1, 8ul) - 8; stir(); return w && w != BACK(); }
/* the list is never started */
word unread(int n, ...) { seen = BACK(); return n; }
