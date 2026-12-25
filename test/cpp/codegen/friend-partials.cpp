// cpp-owed-1224: a class template asks as a friend when its partial specialization is matched, [temp.spec.partial.match]/2 with [class.friend]: by a member, a
// type, an alias, a requirement and a base cast
extern "C" int printf(const char *, ...);
template <class...> using vt = void; template <class T> T &&dv();
template <class T, class = void> struct up { static const int v = 0; }; template <class T> struct up<T, vt<decltype(static_cast<typename T::Bs &>(dv<T &>()))>> { static const int v = 1; };
template <class T, class = void> struct uf { static const int v = 0; }; template <class T> struct uf<T, vt<decltype(dv<T &>().p)>> { static const int v = 1; };
template <class T, class = void> struct ut { static const int v = 0; }; template <class T> struct ut<T, vt<typename T::X>> { static const int v = 1; };
template <class T, class = void> struct us { static const int v = 0; }; template <class T> struct us<T, vt<decltype(T::s)>> { static const int v = 1; };
template <class T> using alp = decltype(dv<T &>().p); template <class T, class = void> struct ua { static const int v = 0; }; template <class T> struct ua<T, vt<alp<T>>> { static const int v = 1; };
template <class T> concept cp = requires(T &t) { t.p; }; template <class T, class = void> struct uc { static const int v = 0; }; template <class T> requires cp<T> struct uc<T, void> { static const int v = 1; };
template <class T, class = void> struct ur { static const int v = 0; }; template <class T> requires requires(T &t) { t.p; } struct ur<T, void> { static const int v = 1; };
template <class T, class = void> constexpr int uv = 0; template <class T> constexpr int uv<T, vt<decltype(dv<T &>().p)>> = 1;
namespace n { template <class T, class = void> struct uf { static const int v = 0; }; template <class T> struct uf<T, vt<decltype(dv<T &>().p)>> { static const int v = 1; }; }
struct K { template <class T, class = void> struct in { static const int v = 0; }; template <class T> struct in<T, vt<decltype(dv<T &>().p)>> { static const int v = 1; }; };
template <class U> struct O { template <class T, class = void> struct in { static const int v = 0; }; template <class T> struct in<T, vt<decltype(dv<T &>().p)>> { static const int v = 1; }; };
struct P { int p; };
struct A { private: int p; static int s; using X = int; using Bs = P; 
  template <class, class> friend struct up; template <class, class> friend struct uf; template <class, class> friend struct ut; template <class, class> friend struct us; template <class, class> friend struct ua; template <class, class> friend struct uc; template <class, class> friend struct ur; };
struct B { private: int p; static int s; using X = int; };
struct E { private: int p; friend struct K; }; struct F { private: int p; template <class, class> friend struct K::in; }; struct G { private: int p; friend struct O<int>; }; struct H { private: int p; template <class> friend struct O; };
struct I { private: int p; template <class, class> friend struct n::uf; };
struct J : private P { using Bs = P; template <class, class> friend struct up; template <class, class> friend struct uf; };
struct L { protected: int p; }; struct M : L { template <class, class> friend struct uf; }; struct N : M {};
int main() {
  printf("A %d%d%d%d%d%d%d\n", uf<A>::v, ut<A>::v, us<A>::v, ua<A>::v, ur<A>::v, uv<A>, n::uf<A>::v);
  printf("B %d%d%d%d%d%d%d\n", uf<B>::v, ut<B>::v, us<B>::v, ua<B>::v, uc<B>::v, ur<B>::v, uv<B>);
  printf("EFGH %d%d %d%d %d %d%d%d\n", K::in<E>::v, O<int>::in<E>::v, K::in<F>::v, O<int>::in<F>::v, O<int>::in<G>::v, O<int>::in<H>::v, O<char>::in<H>::v, K::in<H>::v);
  printf("I %d%d\n", uf<I>::v, n::uf<I>::v); printf("J %d%d\n", up<J>::v, uf<J>::v); printf("M %d%d%d\n", uf<L>::v, uf<M>::v, uf<N>::v);
}
