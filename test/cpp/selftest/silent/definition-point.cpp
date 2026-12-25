// A function template asked from a template before it, its definition naming an alias and a concept declared after its declaration: the
// definition's names as seen by the definition (cpp-struct-bind-1225; 0 0 for the first two before, the operator== dropped out).
extern "C" int printf(const char *, ...);
template <class T> concept eqq = requires(T a) { { a == a }; };
template <class T, bool B = eqq<T>> struct al { static constexpr int v = B; };
namespace n { template <class T> struct it { T *p; }; template <class T> bool operator==(const it<T> &a, const it<T> &b);
  template <class T> using q = const it<T> &; template <class T> concept small = sizeof(T) <= 4;
  template <class T> bool operator==(q<T> a, q<T> b) { return a.p == b.p; } 
  template <class T> int ov(it<T>, long); template <class T> int ov(it<T>, long) { return 1; } template <small T> int ov(it<T>, long); template <small T> int ov(it<T>, long) { return 2; } }
struct I { static constexpr int k = al<n::it<I>>::v; };
template <class T> int first(T t) { return ov(t, 1); }
int main() { n::it<I> a{}; n::it<int> b{}; n::it<long> c{}; printf("%d %d %d %d %d\n", al<n::it<int>>::v, I::k, a == a, first(b), first(c)); }
