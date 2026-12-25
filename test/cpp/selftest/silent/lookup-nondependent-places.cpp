// a call in a template with no dependent argument means what is declared at the definition, [temp.nondep]; by its argument's namespace, unqualified lookup, an operator, a member's body, a default argument
extern "C" int printf(const char *, ...);
namespace N { struct F {}; int fr(F, long) { return 1; } int operator+(F, long) { return 1; } int two(F, F) { return 1; } template <class T> int tm(F, T) { return 1; } }
int un(long) { return 1; }
template <class T> int adl() { return fr(N::F{}, 1); } template <class T> int unq() { return un(1); } template <class T> int op() { return N::F{} + 1; } template <class T> int tmp() { return tm(N::F{}, 1); }
template <class T> int loc() { N::F f; int k = 1; return fr(f, k); } template <class T> int lam() { return [] { return fr(N::F{}, 1); }(); } template <class T> int dep(T k) { return fr(N::F{}, k); }
template <class T> struct S { int m() { return fr(N::F{}, 1); } int d = fr(N::F{}, 1); int a(int q = fr(N::F{}, 1)) { return q; } static int s; }; template <class T> int S<T>::s = fr(N::F{}, 1);
auto gl = [](auto) { return fr(N::F{}, 1); }; template <class T> int siz() { return sizeof(fr(N::F{}, 1)) + fr(N::F{}, 'a'); }
namespace N { int fr(F, int) { return 5; } int operator+(F, int) { return 5; } int tm(F, int) { return 5; } } int un(int) { return 5; }
int main() { printf("%d %d %d %d %d %d %d %d %d %d %d %d %d\n", adl<int>(), unq<int>(), op<int>(), tmp<int>(), loc<int>(), lam<int>(), dep(1), S<int>().m(), S<int>().d, S<int>().a(), S<int>::s, gl(1), siz<int>()); }
