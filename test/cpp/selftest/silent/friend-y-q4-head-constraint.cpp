// cpp-friends-2-1224, a806's q4: g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// heads with different constraints are different templates: f(C()) calls the constrained one, no friend (expected 0 1)
template<class T> concept K = sizeof(T) > 1;
class C;
template<class T> int f(T);
template<K T> int f(T);
class C { int p = 1; template<class T> friend int f(T); };
template<class T> int f(T t) { return requires { t.p; }; }
template<K T> int f(T t) { return requires { t.p; }; }
template<class T> int h(T t) { return f<T>(t); }
struct Z { char c; };
int main() { out(f(C()), 1); }
