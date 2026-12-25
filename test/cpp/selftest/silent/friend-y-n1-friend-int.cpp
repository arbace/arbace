// friends-2 (2): `friend F;` of a template parameter F = int befriends nothing ([class.friend]/3), not a class called F. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct F { template<class T> static int g(T t) { return requires { t.p; }; } };
template<class F> class C { int p = 1; friend F; };
int main() { out(F::g(C<int>()), F::g(C<F>())); }
