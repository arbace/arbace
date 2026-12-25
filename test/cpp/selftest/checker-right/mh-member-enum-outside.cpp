// A member enumeration defined outside its class, class template, [temp.mem.enum], under the header's
// own names; explicitly specialized, [temp.expl.spec]/1; an opaque declaration and its definition are one type, [dcl.enum]/3.
extern "C" int printf(const char *, ...); struct T { char c[40]; };
template <class T> struct V { enum E : int; enum class F : short; E e; static int g(F); };
template <class A> enum V<A>::E : int { a = sizeof(A), b = sizeof(T) };
template <class A> enum class V<A>::F : short { a = sizeof(A) + 1, b = a + 1, c };
template <class A> int V<A>::g(F f) { switch (f) { case F::a: return 1; case F::b: return sizeof(T); default: return (int)f; } }
template <class T> struct W { enum E : int; };
template <> enum W<char>::E : int { z = 11 };
template <class T> enum W<T>::E : int { z = sizeof(T) };
struct P { enum E : int; enum class F : long; int f(E); };
namespace n { struct Q { enum E : char; }; enum class G : int; int f(G); }
enum P::E : int { a = 3, b };
enum class P::F : long { a = 7 };
enum n::Q::E : char { c = 'x' };
enum class n::G : int { k = 9 };
int n::f(G g) { return (int)g; }
int P::f(E e) { return e + b; }
enum class H : int; int f(H); int f(int) { return -1; } enum class H : int { h = 5 }; int f(H x) { return (int)x; }
int main() {
  V<short> v{V<short>::b}; P p;
  printf("%d %d %d %d %d\n", (int)V<short>::a, v.e, V<char>::g(V<char>::F::b), V<int>::g(V<int>::F::c), (int)sizeof(V<int>::F));
  printf("%d %d %d\n", (int)W<int>::z, (int)W<long>::z, (int)W<char>::z);
  printf("%d %d %d %d %d %d\n", p.f(P::a), (int)P::F::a, n::Q::c, n::f(n::G::k), f(H::h), (int)sizeof(n::Q::E));
}
