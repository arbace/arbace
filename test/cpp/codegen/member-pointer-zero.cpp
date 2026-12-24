extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
struct K { int m; int n; int f() { return 1; } virtual int v() { return 2; } }; typedef int K::*DP; typedef int (K::*FP)();
DP gm = 0; FP gmf = 0; DP a[3] = { 0, &K::n }; FP b[2] = { &K::v }; DP z; FP zf; DP z2[2]; const DP cn = nullptr; constexpr DP ce = nullptr; constexpr FP cf = nullptr; constexpr DP ca[2] = { nullptr, &K::m };
struct S { int i; DP d; FP f; DP e[2]; }; S s0; S s1 = { 1, 0, 0, { &K::m } }; constexpr S s2{}; S s3 = { 5 }; static S arr[2] = { { 7, &K::n } }; struct T : S { DP g = 0; int h = 4; }; T t0; T t1 = { { 1 }, &K::m }; union U { DP d; int i; }; U u0 = { 0 }; U u1; struct N { int q; S in; }; N n0; N n1 = { 3 };
template <class C> struct W { static int C::*p; static int C::*p0; }; template <class C> int C::*W<C>::p = 0; template <class C> int C::*W<C>::p0; thread_local DP tl; thread_local FP tf = 0;
int main() {
  static DP l = 0; static DP l0; static S ls; static FP lf; DP v[2] = {}; S vs = {}; S *ns = new S(); 
  P(gm == 0); P(gmf == 0); P(a[0] == 0); P(a[1] == &K::n); P(a[2] == 0); P(b[0] == &K::v); P(b[1] == 0); P(z == 0); P(zf == 0); P(z2[1] == 0); P(cn == 0); P(ce == 0); P(cf == 0); P(ca[0] == 0); P(ca[1] == &K::m); printf("\n");
  P(s0.d == 0); P(s0.f == 0); P(s0.e[1] == 0); P(s1.d == 0); P(s1.e[0] == &K::m); P(s1.e[1] == 0); P(s2.d == 0); P(s2.e[1] == 0); P(s3.d == 0); P(s3.f == 0); P(arr[0].d == &K::n); P(arr[0].e[0] == 0); P(arr[1].d == 0); P(t0.d == 0); P(t0.g == 0); P(t0.h); P(t1.d == 0); P(t1.g == &K::m); P(u0.d == 0); P(u1.d == 0); P(n0.in.d == 0); P(n1.in.e[1] == 0); printf("\n");
  P(W<K>::p == 0); P(W<K>::p0 == 0); P(tl == 0); P(tf == 0); P(l == 0); P(l0 == 0); P(ls.d == 0); P(ls.e[0] == 0); P(lf == 0); P(v[1] == 0); P(vs.d == 0); P(ns->d == 0); P(ns->e[1] == 0); K k; k.m = 5; k.n = 6; P(k.*a[1]); P((k.*b[0])()); gm = &K::n; P(k.*gm); printf("\n");
}
