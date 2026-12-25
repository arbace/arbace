// cpp-friends-2-1224, a806's q6: g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a requires-clause after the head: not the unconstrained template (expected 0)
template<class T> concept K = sizeof(T) > 1;
class C;
template<class T> requires K<T> int f(T);
class C { int p = 1; template<class T> friend int f(T); };
template<class T> requires K<T> int f(T t) { return requires { t.p; }; }
int main() { out(f(C())); }
