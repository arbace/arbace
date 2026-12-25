/* C23's nullptr: an argument, a result, a comparison's operand, an initializer, a pointer to a function, a condition, an object of its
   type (c-ordinary-1224; not yet before). gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

typedef typeof (nullptr) null_t;
struct node { int v; struct node *next; void (*show) (int); };
static struct node last = { 3, nullptr, nullptr };
static int is_null (const int *p) { return p == nullptr; }
static const char *name (int i) { return i ? "some" : nullptr; }
static void show (int v) { printf ("%d\n", v); }
static int count (const struct node *n) { int k = 0; for (; n != nullptr; n = n->next) k++; return k; }

int main (void) {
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
