// cpp-diff-2-1223: pointers of a class and its base compared either way round, pointers to members in their composite type, reinterpret_cast between them moving nothing
#include <cstdio>
namespace y1 {
extern "C" int printf(const char *, ...); struct A { int x = 3; int f() { return 1; } }; 
template <class P, class M> int t1(P a, M ma) { if constexpr (requires { a->*ma; }) return 1; else return 0; }
template <class P> int t2(P a) { if constexpr (requires { a && a; }) return 1; else return 0; }
template <class P, class Q> int t3(P a, Q b) { if constexpr (requires { a && b; }) return 1; else return 0; }
int run() { A a; int i = 1; printf("%d %d %d %d\n", t1(&a, &A::x), t2(&a), t3(&i, &a), t3(&a, &i)); return 0; }
}
namespace y2 {
extern "C" int printf(const char *, ...);
struct Z { int z = 9; }; struct A { int x = 3; int f() { return x; } }; struct B : Z, A { int y = 5; }; struct V { virtual ~V() {} int v = 1; }; struct W : B, virtual V { int w = 2; };
template <class T, class U> int lt(T a, U b) { return (a < b) * 8 + (a <= b) * 4 + (a == b) * 2 + (a != b); }
int run() {
  B b; A *pa = &b; B *pb = &b; const A *ca = &b; Z *pz = &b; B *nb = nullptr; A *na = nullptr; W w; V *pv = &w; W *pw = &w;
  printf("%d %d %d %d\n", pa == pb, pb == pa, ca == pb, pb == ca); printf("%d %d %d %d\n", lt(pa, pb), lt(pb, pa), lt(pz, pb), lt(pb, pz));
  printf("%d %d %d %d\n", nb == na, na == nb, pb == na, nb == pa); printf("%d %d %d %d\n", pv == pw, pw == pv, (void *)pa == pb, pb == (void *)pa);
  int A::*ma = &A::x; int B::*mb = ma; int B::*my = &B::y; int (A::*mf)() = &A::f; int (B::*mg)() = mf;
  printf("%d %d %d %d %d %d\n", ma == mb, mb == ma, ma == my, my != ma, mf == mg, mg == mf); int A::*n = nullptr; printf("%d %d\n", n == my, my == n);
  decltype(nullptr) np = nullptr; printf("%d %d %d\n", (int)(long)np, (int)reinterpret_cast<long>(nullptr), (int)(unsigned long long)np); return 0; }
}
namespace y3 {
extern "C" int printf(const char *, ...);
struct Z { int z = 9; }; struct A { int x = 3; int f() { return x; } int g() const noexcept { return x + 1; } }; struct B : Z, A { int y = 5; int h() { return y; } };
int f(const int (*)[3]) { return 1; } int f(const void *) { return 2; } int g(const int *const *) { return 3; } int g(const void *) { return 4; } int h(const int A::*) { return 5; } int h(bool) { return 6; }
int run() {
  B b; A *pa = &b; B *pb = &b; int k = 1; int arr[3] = {1, 2, 3}; int *p = &k; int A::*ma = &A::x; const int B::*cb = ma; int (A::*mf)() = &A::f; int (B::*mh)() = &B::h; int (A::*mc)() const = &A::g; int B::*n = nullptr;
  const int(*ca)[3] = &arr; int(*ua)[] = &arr; const int *const *cpp = &p; printf("%d %d %d %d\n", f(&arr), g(&p), h(&A::x), (*ca)[1] + (*ua)[2] + **cpp);
  printf("%d %d %d\n", b.*cb, (b.*(k ? mf : mh))(), (b.*(k ? mh : mf))()); printf("%d %d %d %d\n", b.*(k ? ma : &B::y), b.*(k ? &B::y : ma), (k ? nullptr : n) == n, (k ? n : nullptr) == nullptr);
  printf("%d %d %d %d\n", ma == cb, cb == ma, mc == &A::g, &arr == ca); printf("%d %d\n", reinterpret_cast<B *>(pa) == static_cast<void *>(pa), reinterpret_cast<A *>(pb) == static_cast<void *>(pb));
  A &ra = b; printf("%d %d\n", &reinterpret_cast<B &>(ra) == static_cast<void *>(&ra), &reinterpret_cast<A &>(b) == static_cast<void *>(&b)); printf("%d %d\n", (B *)pa == pb, &(B &)ra == pb);
  int B::*rb = reinterpret_cast<int B::*>(ma); printf("%d %d\n", rb == &B::z, reinterpret_cast<int A::*>(rb) == ma); return 0; }
}
int main() {
  try { printf("y1\n"); y1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("y2\n"); y2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("y3\n"); y3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
