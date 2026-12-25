// cpp-friends-2-1224, a80665d's c3: Sm<W> before a later parameter named W: still ::W, the same head
// g++ 15.2 and clang++ 23 print "1" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// Sm<W> before a later parameter named W in the friend: W there is still ::W ([basic.scope.pdecl]), the same head as the template's
// Sm<W> T with its later parameter V, befriended (expected 1)
struct W { int x; };
template<class T, class U> concept Sm = sizeof(T) == sizeof(U);
class C;
template<Sm<W> T, class V> int f(T, V);
class C { int p = 1; template<Sm<W> T, class W> friend int f(T, W); };
template<Sm<W> T, class V> int f(T t, V) { return requires { t.p; }; }
int main() { out(f(C(), 1)); }
