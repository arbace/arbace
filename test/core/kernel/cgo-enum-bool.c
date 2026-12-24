/* C23's enumeration over bool (enum-bool-1224) where c2r refuses the construct by name: _Atomic, nullptr, a bit-field assignment's value; and a NaN (the fault enum-byte: refused).
   nullptr as a value is here too: cgo left each function that names one to cf2g's tier ("a literal nil"). Arbace's own, EPL-1.0. */
#include <stdio.h>
enum eb : _Bool { F, T };
typedef enum eb eb;
struct s { eb b : 1; unsigned c : 3; eb d : 1; };
struct p { int *p; void (*f)(void); };
static int n = 3;
static void atomics(void) {
  _Atomic eb at = n; printf("%d", at + 1); at = 256; printf(" %d", at); at = 0; at |= 2; printf(" %d", at); at++; printf(" %d", at); at--; printf(" %d", at);
  at += 4; printf(" %d\n", at);
}
static void bits(void) {
  struct s s = {n, n, n}; int x = (s.b = 256), y = (s.d = 6) + 1; printf("%d %d %d", x, y, s.c);
  x = --s.d; y = s.d |= 4; printf(" %d %d %d\n", x, y, s.c);
}
static int *null(void) { return nullptr; }
static int is_null(const int *p) { return p == nullptr; }
static _Bool truth(int k) { return k ? (_Bool)nullptr : 1; }
static void nulls(void) {
  int *p = &n; printf("%d %d\n", is_null(p), is_null(nullptr));
  p = nullptr; printf("%d %d %d\n", p == 0, !p, null() == p);
  p = n ? nullptr : &n; printf("%d\n", p == (void *)0);
  _Bool b = 1; b = nullptr; eb e = T; e = nullptr; printf("%d %d %d %d\n", b, e, truth(1), truth(0));
  struct p s = {&n, nullptr}; printf("%d %d\n", *s.p, s.f == nullptr); s = (struct p){nullptr}; printf("%d\n", s.p != nullptr);
  typeof(nullptr) z = nullptr; p = z; printf("%d %d %zu %d\n", p == nullptr, z == nullptr, sizeof z, nullptr ? 1 : 2);
  if (nullptr) printf("no\n"); else printf("yes\n");
}
static void nan(void) { eb e = F; e = __builtin_nan(""); printf("%d %d\n", e, (eb)-__builtin_inf()); }
int main(void) { nan(); atomics(); bits(); nulls(); return 0; }
