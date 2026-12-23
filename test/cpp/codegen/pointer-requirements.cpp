// cpp-diff-2-1223: which built-in operations, conversions and casts of pointers a requirement finds well-formed ([expr.add], [expr.rel],
// [expr.eq], [expr.mptr.oper], [expr.static.cast], [expr.reinterpret.cast]): a line an operation, a digit an expression
extern "C" int printf(const char *, ...);
struct A { int x; int f() { return 1; } }; struct B : A { int y; }; struct N { int z; }; enum E { e0 }; enum class S { s0 };
#define T(...) printf("%d", (int)(requires { __VA_ARGS__; }))
template <class IP, class LP, class AP, class BP, class NP, class VP, class CP, class CV, class FP, class MA, class MB, class MF, class I, class D, class En, class Sc, class Np, class AO, class BO, class NO>
void run(IP i, LP l, AP a, BP b, NP n, VP v, CP c, CV cv, FP f, MA ma, MB mb, MF mf, I k, D d, En e, Sc s, Np np, AO ao, BO bo, NO no) {
  T(i = l); T(i = v); T(v = i); T(a = b); T(b = a); T(a = n); T(i = c); T(c = i); T(cv = v); T(v = cv); T(i = np); T(i = k); T(i = 0); T(i = nullptr); T(k = i); T(d = i); T(f = i); T(v = f); T(f = v); T(i = e); printf("\n");
  T(i - i); T(i - l); T(a - b); T(a - n); T(v - v); T(i - c); T(f - f); T(i - k); T(k - i); T(i + i); T(v + k); T(v - k); T(f + k); T(i + d); T(i + e); T(i + s); T(k + i); T(np + k); T(i - np); T(cv - v); printf("\n");
  T(i < i); T(i < l); T(a < b); T(a < n); T(i < v); T(v < v); T(f < f); T(i < k); T(i < 0); T(i < np); T(np < np); T(i < c); T(a < np); T(f < v); T(e < i); T(s < s); printf("\n");
  T(i == i); T(i == l); T(a == b); T(a == n); T(i == v); T(f == f); T(f == v); T(i == k); T(i == 0); T(i == np); T(np == np); T(np == 0); T(np == k); T(f == np); T(ma == ma); T(ma == np); T(ma == mb); T(ma == mf); T(ma < ma); T(ma == 0); T(mf == np); T(i == c); T(ma == i); printf("\n");
  T(ao.*ma); T(ao.*mb); T(bo.*ma); T(no.*ma); T(a->*ma); T(b->*ma); T(n->*ma); T(i->*ma); T(ao->*ma); T(a.*ma); T(ao.*i); T(ao.*k); T((ao.*mf)()); T((a->*mf)()); T((ao.*mf)(1)); T(k.*ma); T((no.*mf)()); printf("\n");
  T(static_cast<IP>(l)); T(static_cast<IP>(v)); T(static_cast<VP>(i)); T(static_cast<IP>(k)); T(static_cast<I>(i)); T(static_cast<BP>(a)); T(static_cast<NP>(a)); T(static_cast<IP>(c)); T(static_cast<D>(i)); T((IP)l); T((IP)k); T((IP)d); T((D)i); T((I)i); T((char)k); T((IP)c); T((IP)np); T(static_cast<IP>(np)); T(static_cast<long>(np)); T((long)np); T(static_cast<MB>(ma)); T(static_cast<MA>(mb)); T((IP)e); T((En)i); T(static_cast<bool>(i)); T((bool)np); T(static_cast<bool>(np)); T((IP)ma); printf("\n");
  T(reinterpret_cast<IP>(l)); T(reinterpret_cast<IP>(k)); T(reinterpret_cast<long>(i)); T(reinterpret_cast<D>(i)); T(reinterpret_cast<I>(k)); T(reinterpret_cast<I>(d)); T(reinterpret_cast<IP>(c)); T(reinterpret_cast<IP>(np)); T(reinterpret_cast<long>(np)); T(const_cast<IP>(c)); T(const_cast<LP>(i)); T(const_cast<CP>(i)); T(const_cast<I>(k)); T(reinterpret_cast<NO &>(ao)); T(reinterpret_cast<IP>(d)); printf("\n");
  T(*v); T(*i); T(*k); T(*f); T(v[0]); T(i[k]); T(k[i]); T(i[i]); T(i[d]); T(f[0]); T(i++); T(v++); T(f++); T(-i); T(+i); T(~i); T(!i); T(i & k); T(i && a); T(i ? 1 : 2); T(k ? i : v); T(k ? i : l); T(k ? a : b); T(k ? i : 0); T(k ? i : np); T(k ? i : k); T(k ? c : i); T(k ? i : n); T(i += k); T(i += i); T(i -= d); T(i *= k); T(v += 1); T(delete i); T(delete k); T(np++); T(*np); printf("\n");
}
struct O { static int ip(int *) { return 1; } static int bp(B *) { return 1; } static int vp(void *) { return 1; } static int cp(const int *) { return 1; } static int k(int) { return 1; } static int d(double) { return 1; } static int fp(void (*)()) { return 1; } static int ma(int A::*) { return 1; } static int mb(int B::*) { return 1; } static int b(bool) { return 1; } static int ap(A *) { return 1; } static int rp(int *&) { return 1; } static int crp(const int *const &) { return 1; } static int e(E) { return 1; } };
template <class O, class IP, class LP, class AP, class BP, class VP, class CP, class FP, class MA, class MB, class I, class Np> void args(IP i, LP l, AP a, BP b, VP v, CP c, FP f, MA ma, MB mb, I k, Np np) {
#define U(g) T(O::g(i)); T(O::g(l)); T(O::g(a)); T(O::g(b)); T(O::g(v)); T(O::g(c)); T(O::g(f)); T(O::g(ma)); T(O::g(mb)); T(O::g(k)); T(O::g(np)); T(O::g(0)); T(O::g("s")); printf(" ")
  U(ip); U(bp); U(vp); U(cp); U(k); U(d); U(fp); U(ma); U(mb); U(b); U(ap); U(rp); U(crp); U(e); printf("\n");
}
void fn() {}
int main() {
  int k = 1; long l = 2; A a; B b; N n; const int c = 3;
  run(&k, &l, &a, &b, &n, (void *)&k, &c, (const void *)&k, &fn, &A::x, &B::y, &A::f, k, 1.5, e0, S::s0, nullptr, a, b, n);
  args<O>(&k, &l, &a, &b, (void *)&k, &c, &fn, &A::x, &B::y, k, nullptr);
}
