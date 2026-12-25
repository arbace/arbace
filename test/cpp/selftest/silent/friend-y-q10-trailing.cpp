// cpp-friends-2-1224, a80665d's q10: a trailing requires-clause, the same befriended, an unconstrained friend another template
// g++ 15.2 and clang++ 23 print "1 0".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a trailing requires-clause: the same one befriended, an unconstrained friend another template (expected 1 0)
template<class T> concept K = sizeof(T) > 1;
class C;
template<class T> int f(T) requires K<T>;
template<class T> int k(T) requires K<T>;
class C { int p = 1; template<class U> friend int f(U) requires K<U>; template<class U> friend int k(U); };
template<class T> int f(T t) requires K<T> { return requires { t.p; }; }
template<class T> int k(T t) requires K<T> { return requires { t.p; }; }
int main() { out(f(C()), k(C())); }
