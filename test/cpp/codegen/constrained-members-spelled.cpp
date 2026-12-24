extern "C" int printf(const char *, ...);
// a definition outside the class whose requires-clause is spelled otherwise than its declaration's
namespace n { template <class T> concept Bg = sizeof(T) > 2; }
using namespace n;
template <class T> struct A { int g() requires Bg<T>; int g(); };
template <class T> int A<T>::g() requires n::Bg<T> { return 3; }
template <class T> int A<T>::g() { return 4; }
template <class T> struct B { int f() requires Bg<typename T::x>; int f() requires Bg<typename T::y>; int f(); };
template <class x> int B<x>::f() requires Bg<typename x::x> { return 1; }
template <class x> int B<x>::f() requires Bg<typename x::y> { return 2; }
template <class x> int B<x>::f() { return 5; }
struct X { using x = int; using y = char; }; struct Y { using x = char; using y = int; }; struct Z { using x = char; using y = char; };
int main() { printf("%d %d %d %d %d\n", A<int>().g(), A<char>().g(), B<X>().f(), B<Y>().f(), B<Z>().f()); }
