// cpp-friends-2-1224, a806's q5: g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// the same head spelled through a typedef, and with a top-level const: the same template, befriended (expected 1 1)
typedef unsigned long sz;
class C;
template<sz N> int f(int);
template<int N> int k(int);
class C { int p = 1; template<unsigned long N> friend int f(int); template<const int N> friend int k(int); };
template<sz N> int f(int) { C c; return requires { c.p; }; }
template<int N> int k(int) { C c; return requires { c.p; }; }
int main() { out(f<1>(0), k<1>(0)); }
