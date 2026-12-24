// a32a's second reading (cba44441b6), its v3/e4 as described: `decltype(t.x + k)` and `decltype(a.x + b)`, one template. g++ 15.2 and clang++ 23 print the .out (main's run of this text).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct C { int x = 0; private: int p = 1; template<class T> friend auto g(T t, int k) -> decltype(t.x + k); };
template<class U> auto g(U a, int b) -> decltype(a.x + b) { return requires { a.p; }; }
int main() { out(g(C(), 1)); }
