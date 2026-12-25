// cx2-friend-decltype-1225: the namespace's template takes the friend definition's requires-clause with its names (refused, "unknown name"); g++ 15.2 calls the two ambiguous, clang++ 23 prints the .out
extern "C" int printf(const char *, ...); template <class T> concept Small = sizeof(T) < 100;
namespace n { template <class U> requires Small<U> int c1(U); struct A { char p = 5; template <class T> requires Small<T> friend int c1(T t) { return t.p; } }; struct B : A { char x[200]; }; }
int main() { n::A a; printf("%d ", c1(a)); auto q = [](auto x) { return requires { c1(x); }; }; printf("%d %d\n", q(a), q(n::B())); }
