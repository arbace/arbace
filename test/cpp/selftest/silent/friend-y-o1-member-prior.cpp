// friends-2 (3): in O::C, `friend class F;` after O's own `class F;` names O::F ([dcl.type.elab], [namespace.memdef]/3), not ::F as well. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct F { template<class T> static int g(T t) { return requires { t.p; }; } };
struct O { class F; class C { int p = 1; friend class F; }; class F { public: template<class T> static int g(T t) { return requires { t.p; }; } }; };
int main() { out(O::F::g(O::C()), F::g(O::C())); }
