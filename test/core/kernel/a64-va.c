/* A list of variable arguments for aarch64, a structure of 32 bytes there and no array (doc/core/SPEC.md §15.69): made, read, copied, handed on by value
   to C and taken from it, shared by its address, held in a structure. More arguments than registers, so that a list goes from the one place to
   the other. The harness's own functions are gcc's, on the other side of each call. Arbace's own, EPL-1.0. */
/* c2r-text: core::ffi::VaList */
/* c2r-text: next_arg::<i32>() */
/* c2r-mutant: va-ptr-copy */
/* c2r-mutant: va-member */
/* c2r-mutant: va-proto */
typedef __builtin_va_list list;
#define OPEN(l, last) __builtin_va_start(l, last)
#define NEXT(l, type) __builtin_va_arg(l, type)
#define SHUT(l) __builtin_va_end(l)
struct order { const char *kinds; list *rest; };
struct tray { int used; list rest; };
extern long weigh(const char *kinds, list l);          /* the harness's: reads the list */
extern long weigh_order(const struct order *o);

/* one kind a letter: an int, an unsigned, a long, a pointer to an int */
static long one(char kind, list *l)
{
  switch (kind) {
  case 'i': return NEXT(*l, int);
  case 'u': return NEXT(*l, unsigned);
  case 'l': return NEXT(*l, long);
  default: return *NEXT(*l, int *);
  }
}
long tally(const char *kinds, ...)
{
  list l;
  long t = 0;
  OPEN(l, kinds);
  for (; *kinds; kinds++) t = t * 3 + one(*kinds, &l);
  SHUT(l);
  return t;
}
/* read here, without a function between */
int greatest(int n, ...) { list l; int m = -1000; OPEN(l, n); while (n-- > 0) { int v = NEXT(l, int); if (v > m) m = v; } SHUT(l); return m; }
/* only handed on: the shape a report with a format has */
long report(int skip, const char *kinds, ...) { list l; long w; OPEN(l, kinds); w = weigh(kinds, l); SHUT(l); return w + skip; }
long pass_on(const char *kinds, list l) { return weigh(kinds + 0, l) * 2; }
/* taken from C, and read */
long taken(int n, list l) { long s = 0; while (n--) s = s * 2 + NEXT(l, long); return s; }
/* twice over the same arguments: a copy, and a second start */
long twice(int n, ...)
{
  list l, again;
  long s = 0;
  int k;
  OPEN(l, n);
  __builtin_va_copy(again, l);
  for (k = 0; k < n; k++) s += NEXT(l, long);
  for (k = 0; k < n; k++) s = s * 2 - NEXT(again, long);
  SHUT(again);
  SHUT(l);
  OPEN(l, n);
  s += NEXT(l, long);
  SHUT(l);
  return s;
}
/* behind a pointer in a structure, and in one */
long ordered(const char *kinds, ...) { list l; long w; OPEN(l, kinds); struct order o = { kinds, &l }; w = weigh_order(&o); SHUT(l); return w; }
long in_order(const struct order *o) { list l; long w; __builtin_va_copy(l, *o->rest); w = one(*o->kinds, &l); SHUT(l); return w; }
long from_tray(struct tray *t, const char *kinds) { return t->used + weigh(kinds, t->rest); }
