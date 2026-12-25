/* ci-run verdict: exit 0. (c-pp-context-1224) Where a macro is off (C23 6.10.5.5 leaves part of it open): only while its own expansion is
   read, as gcc 15.2 has it. The idioms that repeat a macro by __VA_OPT__ or by a deferred name, names whose `(` stands after the expansion
   that gave them, and the directives a look for that `(` does not pass. Every string is gcc's. */
int strcmp (const char *, const char *);
#define S(...) #__VA_ARGS__
#define XS(...) S(__VA_ARGS__)
#define ID(...) __VA_ARGS__
#define CAT(a, b) a ## b
#define EMPTY()
#define SAME(text, ...) if (strcmp (XS (__VA_ARGS__), text)) return __LINE__

/* for each argument */
#define PARENS ()
#define EXPAND(...) EXPAND2 (EXPAND2 (EXPAND2 (__VA_ARGS__)))
#define EXPAND2(...) EXPAND1 (EXPAND1 (EXPAND1 (__VA_ARGS__)))
#define EXPAND1(...) __VA_ARGS__
#define FOR_EACH(m, ...) __VA_OPT__ (EXPAND (HELPER (m, __VA_ARGS__)))
#define HELPER(m, a, ...) m (a) __VA_OPT__ (AGAIN PARENS (m, __VA_ARGS__))
#define AGAIN() HELPER
#define PLUS(x) + x
#define NAME(x) CAT (n_, x),
enum { FOR_EACH (NAME, a, b, c, d, e) n_last };

/* a deferred name */
#define DEFER(id) id EMPTY ()
#define OBSTRUCT(...) __VA_ARGS__ DEFER (EMPTY) ()
#define DOWN_5 4
#define DOWN_4 3
#define DOWN_3 2
#define DOWN_2 1
#define DOWN_1 0
#define IF_0(t)
#define IF_1(t) t
#define IF_2(t) t
#define IF_3(t) t
#define IF_4(t) t
#define IF_5(t) t
#define XCAT(a, b) CAT (a, b)
#define REPEAT(n, m) XCAT (IF_, n) (OBSTRUCT (REPEAT_I) () (XCAT (DOWN_, n), m) OBSTRUCT (m) (n))
#define REPEAT_I() REPEAT

#define f(a) a*g
#define g(a) f(a)
#define o1 o2 x
#define o2 o1 y
#define F() G
#define G() F
#define self self CAT (se, lf) S (self)
#define h(x) [x]
#define V(p, ...) p ## __VA_OPT__ (V (__VA_ARGS__)) W
#define W V
int k (int x) { return x + 100; }
#define k(x) ((x) + 1)
#define K1 k
#define K2(x) k

struct S { int (*k) (int); int n; };
static int (fd) (int x) { return x + 200; }
#define fd(x) (x)
static int fe
#undef EMPTY
  (int);
#define EMPTY()

int
main (void)
{
  if (n_e != 4 || n_last != 5 || 0 FOR_EACH (PLUS, 1, 2, 3, 4, 5, 6, 7, 8, 9) != 45) return 1;
  if (0 EXPAND (REPEAT (5, PLUS)) != 15) return 2;
  SAME ("2 REPEAT_I () (0, S) S (1) \"2\"", 2 REPEAT (2, S));
  SAME ("2*9*g", f (2) (9));
  SAME ("1*g(2)(3)", g (1)(2)(3));
  SAME ("o1 y x", o1);
  SAME ("G", F ()()()()());
  SAME ("ID (3) 4", ID (ID) (3) ID (4));
  SAME ("self self \"self\"", self);
  SAME ("[h] [[1]] [h (2)]", h (h) h (h (1)) ID (h (h EMPTY () (2))));
  SAME ("1V (2) V V V", V (1, 2) W EMPTY () V);
  /* a directive ends the look for a `(`: the function is called, not the macro */
  int r = k
#define UNUSED
  (4);
  if (r != 104 || k
      (4) != 5 || k (
#if 1
      4
#endif
      ) != 5) return 3;
  /* nor where the name comes from another macro */
  int s = K1
#undef UNUSED
  (4), t = K2 (1)
#line 80
  (4);
  if (s != 104 || t != 104 || K1 (4) != 5 || K2 (1) (4) != 5) return 4;
  /* a member's name, a declared function's */
  struct S m = { k }, *p = &m;
  int u = m.k
#define UNUSED
  (4), v = p->k
#undef UNUSED
  (4);
  if (u != 104 || v != 104 || (fd) (4) != 204 || fe (4) != 304) return 5;
  return 0;
}

#define fe(x) (x)
static int fe
#define UNUSED
  (int x) { return x + 300; }
