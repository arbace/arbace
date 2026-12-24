// friends-2 (3): in O::C, `friend class F;` with no F declared yet names ::F; O::F declared later is not befriended. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct O { class C { int p = 1; friend class F; }; class F { public: template<class T> static int g(T t) { return requires { t.p; }; } }; };
struct F { template<class T> static int g(T t) { return requires { t.p; }; } };
int main() { out(O::F::g(O::C()), F::g(O::C())); }
