// a32a's second reading (cba44441b6), its v3/e3 as described: `decltype(t)` and `decltype(u)` of the parameter, one template. g++ 15.2 and clang++ 23 print the .out (main's run of this text).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct C { int x = 0; private: int p = 1; template<class T> friend int f(T t, decltype(t) *); };
template<class U> int f(U u, decltype(u) *) { return requires { u.p; }; }
int main() { out(f(C(), (C *)0)); }
