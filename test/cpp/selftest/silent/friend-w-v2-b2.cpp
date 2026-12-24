// a32a's second reading (cba44441b6), its v2/b2 as described: a friend `auto f(T t) -> decltype(t.x)` defined as `auto f(U u) -> g++ 15.2 and clang++ 23 print the .out (main's run of this text).
// decltype(u.x)`, one function template ([temp.over.link]/5: the parameters in an expression by their positions).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct C { int x = 0; private: int p = 1; template<class T> friend auto f(T t) -> decltype(t.x); };
template<class U> auto f(U u) -> decltype(u.x) { return requires { u.p; }; }
int main() { out(f(C())); }
