// A declared name is in scope in its own initializer ([basic.scope.pdecl]/1): `void *p = &p;` beside an outer p had taken the outer's
// address, and `int x = x = 2;` written the outer x, without a word (fault-classes-1223).
extern "C" int printf(const char *, ...);
struct node { node *next, *prev; int v; }; struct K { K *self; int n; K(K *s, int n) : self(s), n(n) {} };
int y = 1; void *gp = &gp; namespace a { int y = 5; namespace b { int y = (a::b::y = 2, 7); int *q = &y; } } node gn = {&gn, &gn, sizeof gn};
struct S { static int x; int m = sizeof(m) + sizeof(this->m); static const int k = 3; }; int x = 50; int S::x = k + (x = 4);
int main() {
  int x = 1; void *p = nullptr; node n{nullptr, nullptr, 9}; K k(nullptr, 1); char sz = 0; long i = 5; int arr[2] = {7, 8};
  { int x = x = 2; void *p = &p; node n = {&n, &n, (int)sizeof n}; K k(&k, (int)sizeof k); int sz = sizeof sz; printf("%d %d %d %d %d ", x, p == &p, n.next == &n && n.prev == &n, k.self == &k, sz); }
  { static node n = {&n, &n, 3}; static void *p = &p; static K k = K(&k, 2); printf("%d %d %d ", n.next == &n, p == &p, k.self == &k); }
  { int &x = (int &)arr[1]; int arr[] = {x, x + 1}; auto i = x; { long i = sizeof(i); printf("%d ", (int)i); } printf("%d %d %d ", arr[0], arr[1], i); }
  { int a = 1, b = a + 1, c = b * 2; printf("%d%d%d ", a, b, c); } { int b = 3; { int a = b, b = a + 1; printf("%d%d ", a, b); } }
  for (int x = 0, *p = &x; x < 2; x++) printf("%d ", *p); if (int *p = (int *)&p) printf("%d ", (void *)p == (void *)&p);
  printf("%d %d %d\n", x, p == nullptr, n.next == nullptr); printf("%d %d %d %d %d %d %d\n", y, gp == &gp, a::b::y, a::b::q == &a::b::y, gn.next == &gn, S::x, S().m);
}
