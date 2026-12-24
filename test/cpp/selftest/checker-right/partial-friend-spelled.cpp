// A qualified friend template however it is spelled: a macro's, a comment, nested arguments, a member of the class being defined, an alias
template <class...> using vt = void; template <class T> T &&dv();
#define H(N) template <class Q, class = void> struct N { static constexpr int v = 0; }; template <class Q> struct N<Q, vt<decltype(dv<Q>().p)>> { static constexpr int v = 1; }
#define NS n
#define FR template <class, class> friend struct n::h
#define FQ(X) template <class, class> friend struct X
namespace n { H(h); } H(h); template <class T> struct W { H(h); }; namespace al = n;
class A1 { template <class, class> friend struct NS::h; int p; };
class A2 { FR; int p; };
class A3 { FQ(n::h); int p; };
class A4 { template <class, class> friend struct n:: // here
  /* and */ h; int p; };
template <class T> class A5 { template <class, class> friend struct W<W<T>>::h; int p; };
class A6 { template <class, class> friend struct al::h; int p; };
struct O { H(h); class A7 { template <class, class> friend struct O::h; int p; }; };
class A8 { template <class, class> friend struct O::h; template <class, class> friend struct ::h; int p; };
static_assert(n::h<A1>::v && !h<A1>::v && n::h<A2>::v && !h<A2>::v && n::h<A3>::v && !h<A3>::v && n::h<A4>::v && !h<A4>::v);
static_assert(!n::h<A5<int>>::v && !h<A5<int>>::v && !W<int>::h<A5<int>>::v && n::h<A6>::v && !h<A6>::v);
static_assert(O::h<O::A7>::v && !h<O::A7>::v && O::h<A8>::v && h<A8>::v && !n::h<A8>::v);
int main() {}
