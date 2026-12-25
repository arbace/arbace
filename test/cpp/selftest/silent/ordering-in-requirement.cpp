// [temp.constr.order], [temp.constr.normal]: what the normal forms of two templates' constraints name is substituted by nobody: a decltype over the
// templates' own parameters that says nothing there is no failure of the constraint whose expression asks for the ordering (cpp-struct-bind-1225).
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept;
template <class T> concept vw = requires(T t) { *t.begin(); };
template <class T> using it = decltype(dv<T &>().begin());
template <class T> using ref = decltype(*dv<T &>());
template <class F, class I> concept pred = requires(F f) { f(dv<ref<I>>()); };
struct V { int a[2] = {3, 4}; int *begin() { return a; } }; struct F { bool operator()(int) const { return true; } }; struct G { };
template <vw R, class P> requires pred<P, it<R>> struct fv { R r; P p; fv() = default; fv(R a, P b) : r(a), p(b) { } };
template <class R, class P> fv(R &&, P) -> fv<R, P>;
template <class R, class P> concept can = requires { fv(dv<R>(), dv<P>()); };
template <class R, class P> int f(R, P) { return 1; }
template <vw R, class P> int f(R, P) { return 2; }
template <vw R, class P> requires pred<P, it<R>> int f(R, P) { return 3; }
template <class R, class P> concept calls = requires { f(dv<R>(), dv<P>()); };
template <class R, class P> constexpr int which() { if constexpr (calls<R, P>) return 1; else return 0; }
int main() { V v; printf("%d%d%d %d%d%d %d%d\n", can<V, F>, can<V, G>, can<int, F>, calls<V, F>, calls<V, G>, calls<int, F>, which<V, F>(), which<int, G>());
  printf("%d %d %d %d\n", f(v, F()), f(v, G()), f(1, F()), *fv(V(), F()).r.begin()); }
