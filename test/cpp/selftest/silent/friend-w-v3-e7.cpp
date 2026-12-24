// a32a's second reading (cba44441b6), its v3/e7 as described: the same, ::F then n::F asked: 0 1. g++ 15.2 and clang++ 23 print the .out (main's run of this text).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
class F { public: template<class T> static bool f(T t) { return requires { t.p; }; } };
namespace n {
class C { int p = 1; friend class F; };
class F { public: template<class T> static bool f(T t) { return requires { t.p; }; } };
}
int main() { out(::F::f(n::C()), n::F::f(n::C())); }
