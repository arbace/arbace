// cx2-assert-1225: in a constant expression an array's elements are destroyed in the reverse order ([class.dtor]/14): a member's (it had been left out, 0 for 21), an array of arrays', a base's, a temporary's that a reference extends, an allocated one's
extern "C" int printf(const char *, ...);
struct C { int k; int *n; constexpr C(int k, int *n) : k(k), n(n) {} constexpr ~C() { *n = *n * 10 + k; } }; using T = C[2];
struct A { C a[2]; }; struct B { C a[2][2]; C c; }; struct D : A { C d; }; struct W { C c[2]; constexpr W(int *n) : c{{1, n}, {2, n}} {} constexpr ~W() { *c[0].n = *c[0].n * 10 + 9; } };
struct Z { int *n = nullptr; constexpr ~Z() { if (n) ++*n; } }; struct F { Z a[3]; }; template <class T, int N> struct Arr { T e[N]; }; union U { C c[2]; int i; constexpr U() : i(3) {} constexpr ~U() {} };
constexpr int member() { int n = 0; { A a{{{1, &n}, {2, &n}}}; } return n; }
constexpr int deep() { int n = 0; { B b{{{{1, &n}, {2, &n}}, {{3, &n}, {4, &n}}}, {5, &n}}; } return n; }
constexpr int base() { int n = 0; { D d{{{{1, &n}, {2, &n}}}, {3, &n}}; } return n; }
constexpr int heap() { int n = 0; { A *p = new A{{{1, &n}, {2, &n}}}; delete p; } return n; }
constexpr int body() { int n = 0; { W w(&n); } return n; }
constexpr int few() { int n = 0; { F a{{{&n}}}; a.a[2].n = &n; } return n; }
constexpr int nested() { int n = 0; { Arr<Arr<C, 2>, 2> a{{{{{1, &n}, {2, &n}}}, {{{3, &n}, {4, &n}}}}}; } return n; }
constexpr int none() { int n = 0; { U u; } return n; }
constexpr int extended() { int n = 0; { const T &r = T{{1, &n}, {2, &n}}; n = n * 10 + r[1].k; } return n; }
constexpr int object() { int n = 0; { const A &r = A{{{1, &n}, {2, &n}}}; n = n * 10 + r.a[1].k; } return n; }
int main() {
  constexpr int a = member(), b = deep(), c = base(), d = heap(), e = body(), f = few(), g = nested(), h = none(), i = extended(), j = object();
  printf("%d %d %d %d %d %d %d %d %d %d\n", a, b, c, d, e, f, g, h, i, j);
}
