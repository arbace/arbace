// friends-2 (4): in O::C, O derived from B, `friend class F;` finds B::F, not ::F as well. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct F { template<class T> static int g(T t) { return requires { t.p; }; } };
struct B { class F; };
struct O : B { class C { int p = 1; friend class F; }; };
class B::F { public: template<class T> static int g(T t) { return requires { t.p; }; } };
int main() { out(B::F::g(O::C()), F::g(O::C())); }
