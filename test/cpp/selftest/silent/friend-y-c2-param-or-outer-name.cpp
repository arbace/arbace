// cpp-friends-2-1224, a80665d's c2: Sm<A> of the parameter A against Sm<A> of ::A: two heads, no friend
// g++ 15.2 and clang++ 23 print "0" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// Sm<A> of the template's parameter A against the friend's Sm<A> of ::A (its parameter named B): two heads, the friend another
// template, f(C(), 1) the template's, no friend (expected 0)
struct A { char c; };
template<class T, class U> concept Sm = sizeof(T) == sizeof(U);
class C;
template<class A, Sm<A> T> int f(T, A);
class C { int p = 1; template<class B, Sm<A> U> friend int f(U, B); };
template<class A, Sm<A> T> int f(T t, A) { return requires { t.p; }; }
int main() { out(f(C(), 1)); }
