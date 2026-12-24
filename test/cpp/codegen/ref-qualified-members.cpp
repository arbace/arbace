// Members defined outside their class template that differ by their ref-qualifier or cv-qualifiers alone: each has its own body
// ([temp.mem.func]/1 with [over.load]/2), members, conversion functions and member templates; one of two defined in the class.
extern "C" int printf(const char *, ...);
template <class T> struct A { template <class U> int f(U) &; template <class U> int f(U) &&; template <class U> int f(U) const &; template <class U> operator U() &; template <class U> operator U() &&; int g() const &; int g() &&; int g() volatile &; static int s(); int h(int = 4) &; int h(int = 5) &&; };
template <class T> template <class U> int A<T>::f(U) && { return 2; } template <class T> template <class U> int A<T>::f(U) & { return 1; } template <class T> template <class U> int A<T>::f(U) const & { return 3; }
template <class T> template <class U> A<T>::operator U() && { return 5; } template <class T> template <class U> A<T>::operator U() & { return 4; }
template <class T> int A<T>::g() && { return 7; } template <class T> int A<T>::g() const & { return 6; } template <class T> int A<T>::g() volatile & { return 8; } template <class T> int A<T>::s() { return 9; }
template <class T> int A<T>::h(int a) && { return a * 10; } template <class T> int A<T>::h(int a) & { return a; }
template <class T> struct B { operator int() && { return 2; } operator int() &; int f() && { return 4; } int f() &; };
template <class T> B<T>::operator int() & { return 1; }
template <class T> int B<T>::f() & { return 3; }
int main() { B<int> b; printf("%d %d %d %d\n", B<int>().operator int(), b.operator int(), B<int>().f(), b.f()); A<int> a; const A<int> c{}; volatile A<int> v; printf("%d %d %d\n", a.f(1), A<int>().f(1), c.f(1)); printf("%d %d\n", (int)a, (int)A<int>()); printf("%d %d %d %d\n", c.g(), A<int>().g(), v.g(), a.s()); printf("%d %d\n", a.h(), A<int>().h()); }
