// cpp-friends-2-1224, a80665d's q9: the same type-constraint and requires-clause, the parameters named otherwise: one head, those templates befriended
// g++ 15.2 and clang++ 23 print "1 1".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// the same type-constraint and the same requires-clause, the parameters named otherwise: those templates befriended (expected 1 1)
template<class T> concept K = sizeof(T) > 1;
class C;
template<K T> int f(T);
template<class T> requires K<T> int k(T);
class C { int p = 1; template<K U> friend int f(U); template<class U> requires K<U> friend int k(U); };
template<K T> int f(T t) { return requires { t.p; }; }
template<class T> requires K<T> int k(T t) { return requires { t.p; }; }
int main() { out(f(C()), k(C())); }
