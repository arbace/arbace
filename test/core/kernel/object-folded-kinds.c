/* What gcc 15.2 folds into one function (doc/core/SPEC.md §15.56, "Which clone can be the other's"): two of one body whose parameters are of the same kinds, `num` and `num_too`, `at` and `at_too`, whose pointers name different things; never two with a parameter of another kind, a pointer against
   an integer, a structure against a pointer, two widths, two signs, one that nothing reads as well. c2r takes a function's own name and every clone that could be its folded copy missing from gcc's object for the proof that gcc inlined it, so a gcc that folds more has to fail here:
   the object gcc makes of this file is asked, by the two lines below. Judged with object-folded-kinds.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-folds: num num_too, at at_too */
/* c2r-gcc-apart: ptr_a int_a, rec_b ptr_b, wide_c thin_c, sign_d plain_d, unread_e unread_too_e */
#define APART static __attribute__((__noinline__))
struct pair { long a, b; };
int ask(long);
#define BODY(k) { int r = 0; for (int i = 0; i < 9; i++) r += ask(i) * 3 + ask(i + k); r ^= ask(r); r += ask(r + 1); r += ask(r + 2); return r + *(int *)p; }
#define TAKES(k) { int r = *(int *)p; __typeof__(x) y = x; for (int i = 0; i < 9; i++) r += ask(i) * 5 + ask(i + k); r ^= ask(r); r += ask(r + 1); return r + ((char *)&y)[0]; }
APART int num(void *p, long x) TAKES(11)
APART int num_too(void *p, long x) TAKES(11)
APART int at(void *p, long *x) BODY(12)
APART int at_too(void *p, struct pair *x) BODY(12)
APART int ptr_a(void *p, void *x) TAKES(13)
APART int int_a(void *p, long x) TAKES(13)
APART int rec_b(void *p, struct pair x) TAKES(14)
APART int ptr_b(void *p, struct pair *x) TAKES(14)
APART int wide_c(void *p, int x) TAKES(15)
APART int thin_c(void *p, short x) TAKES(15)
APART int sign_d(void *p, long x) TAKES(16)
APART int plain_d(void *p, unsigned long x) TAKES(16)
APART int unread_e(void *p, int x) BODY(17)
APART int unread_too_e(void *p, struct pair x) BODY(17)
int same(void *p, long n, struct pair *q) { return num(p, n) + 3 * num_too(p, n + 1) + 5 * at(p, &n) + 7 * at_too(p, q); }
int others(void *p, long n, struct pair *q) {
  return ptr_a(p, p == q ? 0 : (void *)n) + 3 * int_a(p, n) + 5 * rec_b(p, *q) + 7 * ptr_b(p, (void *)(n + 1)) + 11 * wide_c(p, (int)n) + 13 * thin_c(p, (short)n) + 17 * sign_d(p, n) + 19 * plain_d(p, (unsigned long)n) + 23 * unread_e(p, 1) + 29 * unread_too_e(p, *q);
}
