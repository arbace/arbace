// cpp-friends-2-1224, a80665d's c1: a type-constraint naming an earlier parameter, renamed: the same head
// g++ 15.2 and clang++ 23 print "1" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// a type-constraint naming an earlier parameter, A in the template and B in the friend: the same head by position, befriended (expected 1)
template<class T, class U> concept Sm = sizeof(T) == sizeof(U);
class C;
template<class A, Sm<A> T> int f(T, A);
class C { int p = 1; template<class B, Sm<B> U> friend int f(U, B); };
template<class A, Sm<A> T> int f(T t, A) { return requires { t.p; }; }
int main() { out(f(C(), 1)); }
