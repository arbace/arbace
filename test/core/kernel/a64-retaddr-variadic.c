/* The way back of a function of variable arguments for aarch64 (doc/core/SPEC.md §15.36, §15.69): c2r's entry lays the arguments out, makes the list and hands
   the address on beside it, so both are asked of each function here: the address after the harness's call, to the byte, and every argument, from the registers
   and from the stack. The options sign an address, which the C's builtin gives without its signature. Arbace's own, EPL-1.0. */
/* c2r-flags: -mbranch-protection=pac-ret */
/* c2r-text: "str x7, [sp, 104]", "add x16, sp, 112", "str x16, [sp, 16]", "str x16, [sp, 24]", "str x16, [sp, 32]", "mov w16, -48", "str w16, [sp, 40]", "str wzr, [sp, 44]" */
/* c2r-text: c2r_ra: *mut u8, c2r_va: core::ffi::VaList) */
/* c2r-text: "hint 25", "stp x29, x30, [sp, -112]!", "mov x29, sp" */
/* c2r-text: "hint 7", "mov x2, x30", "add x3, sp, 16", "bl {body}", "ldp x29, x30, [sp], 112", "hint 29", "ret" */
/* c2r-no-text: "str q0 */
/* c2r-mutant: ra-va-own */
/* c2r-mutant: ra-va-late */
/* c2r-mutant: ra-options */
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

/* one kind a letter: an int, a long, what a pointer leads to */
long tally(long t, const char *kinds, ...)
{
  list l;
  seen = BACK();
  OPEN(l, kinds);
  stir();
  for (; *kinds; kinds++) t = t * 3 + (*kinds == 'i' ? NEXT(l, int) : *kinds == 'l' ? NEXT(l, long) : *NEXT(l, int *));
  SHUT(l);
  return t;
}
/* as many named ones as leave the two registers */
long most(int a, int b, int c, int d, int e, const char *kinds, ...) { list l; long w; seen = BACK(); OPEN(l, kinds); w = weigh(kinds, l); SHUT(l); return w + a + b + c + d + e; }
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
/* a result in memory, whose place is no argument's */
struct quad spread(int n, ...) { struct quad q = { { n } }; list l; OPEN(l, n); stir(); for (int i = 1; i < 4; i++) q.v[i] = NEXT(l, long); SHUT(l); seen = BACK(); return q; }
/* the address asked by an inline function, which is part of this one */
static inline word near(void) { return BACK(); }
int through(int n, ...) { list l; int v; OPEN(l, n); v = NEXT(l, int); SHUT(l); stir(); seen = near(); return v + n; }
/* one of the unit's own, called in it: the place is this unit's, so it is only asked whether it is another than the caller's */
static __attribute__((noinline)) word apart(int n, ...) { list l; word w; OPEN(l, n); w = NEXT(l, word); SHUT(l); stir(); return BACK() + w; }
int not_mine(void) { word w = apart(1, 8ul) - 8; stir(); return w && w != BACK(); }
/* the list is never started */
word unread(int n, ...) { seen = BACK(); return n; }
