// cpp-loud-1224: a template argument reads through a reference of static storage bound to a constexpr object, [expr.const]/4
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int N> struct il { static constexpr int v = N; };
struct S { int z; int a[2]; constexpr int g() const { return z + a[1]; } }; struct T { S s; const S &r; };
constexpr S so{3, {4, 5}}; constexpr const S &sr = so; const S &sq = so; constexpr const int &ir = so.a[1]; constexpr const S &rr = sr; constexpr int ar[] = {6, 7}; constexpr const int (&ra)[2] = ar;
extern int m; int &mr = m; int m = 2; struct K { static constexpr const S &kr = so; }; constexpr T t{{1, {2, 3}}, so};
constexpr const S *ps = &sr; constexpr const int *pz = &sr.a[1]; int w[sr.z]; template <class U> int f() { return il<sr.g()>::v + il<K::kr.a[0]>::v; }
int main() {
  static constexpr const S &lr = so;
  P(il<sr.z>::v, il<sr.z < 4>::v, il<ir>::v, il<rr.a[0]>::v); P(il<ra[1]>::v, il<sq.z>::v, il<K::kr.z>::v, il<lr.z + 1>::v);
  P((int)sizeof(w), f<int>(), il<(&sr == &so)>::v, il<t.r.z>::v); mr = 5; P(ps == &so, *pz, il<ps->z>::v, pz == so.a + 1); P(m, mr, sr.g(), __is_same(il<sr.z>, il<3>));
}
