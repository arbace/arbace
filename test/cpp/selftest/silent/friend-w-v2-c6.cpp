// a32a's second reading of cpp-friends-1224 (cba44441b6), its v2/c6 as described (cpp-friends-review-2-1224.md): an unqualified elaborated g++ 15.2 and clang++ 23 print the .out (main's run of this text).
// friend names the class of the innermost enclosing namespace, n::F, declared there later, not ::F ([namespace.memdef]/3).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
class F;
namespace n {
class C { int p = 1; friend class F; };
class F { public: template<class T> static bool f(T t) { return requires { t.p; }; } };
}
int main() { out(n::F::f(n::C())); }
