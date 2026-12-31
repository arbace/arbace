/* C23's nullptr: an argument, a result, a comparison's operand, an initializer, a pointer to a function, a condition, an object of its
   type (c-ordinary-1224; not yet before). gcc 15.2's answers.
   And null it is whatever bytes such an object holds (a union's other member, memset's), what it is reached by evaluated once
   (small-c2-1231; faults null-bytes, of ci, cgo and c2r: the bytes).
   c2r-run: equal
   Arbace's own. */
#include <stdio.h>
#include <string.h>

typedef typeof (nullptr) null_t;
struct node { int v; struct node *next; void (*show) (int); };
static struct node last = { 3, nullptr, nullptr };
static int is_null (const int *p) { return p == nullptr; }
static const char *name (int i) { return i ? "some" : nullptr; }
static void show (int v) { printf ("%d\n", v); }
static int count (const struct node *n) { int k = 0; for (; n != nullptr; n = n->next) k++; return k; }

static union { null_t n; long l; } u;
static struct { int a; null_t n; } s;
static null_t whole;
static volatile null_t loud;
static int calls;
static null_t *place (void) { calls++; return &s.n; }
static int given (null_t x) { return x ? 1 : 0; }
static int behind (null_t *p) { int *q = *p; return q != 0; }
static void bytes (void) {
  null_t own; union { long l; null_t n; } in = { 9 };
  u.l = 77; memset (&s, 1, sizeof s); memset (&whole, 0xff, sizeof whole); memset ((void *) &loud, 5, sizeof loud); memset (&own, 1, sizeof own);
  int *a = u.n, *b = s.n, *c = whole, *d = loud, *e = own, *f = in.n, *g = *place ();
  printf ("%d %d %d %d %d %d %d\n", !a, !b, !c, !d, !e, !f, !g);
  printf ("%d %d %d %d %d %d\n", (bool) u.n, (void *) u.n != 0, u.n ? 1 : 2, !u.n, u.n || 0, whole ? 1 : 2);
  printf ("%d %d %d %d %ld\n", given (s.n), behind (&s.n), *place () ? 1 : 2, calls, u.l);
  if (own) puts ("own");
  while (s.n) { puts ("s.n"); break; }
}

int main (void) {
  bytes ();
  int x = 1, *q = nullptr;
  null_t n = nullptr;
  struct node first = { 1, &last, show };
  void (*g) (int) = nullptr;
  printf ("%d %d %d\n", is_null (nullptr), is_null (&x), q == nullptr);
  printf ("%s %s\n", name (1), name (0) == n ? "none" : "?");
  if (!g) g = first.show;
  g (count (&first));
  g = nullptr;
  q = x ? &x : nullptr;
  printf ("%d %d %d %zu\n", g == nullptr, last.show == nullptr, *q, sizeof nullptr);
  if (nullptr) puts ("no");
  bool b = nullptr;
  return b || n;
}
