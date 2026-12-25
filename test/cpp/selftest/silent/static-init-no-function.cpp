// cpp-static-init-1225: no function is viable while the class is incomplete, though m is declared before; it had printed 3, evaluated later
extern "C" int printf(const char *, ...); template <class T> T &&dv(); template <class T> constexpr auto only(int) -> decltype(dv<T &>().m) { return 3; }
struct A { int m; static inline int x = only<A>(0); }; int main() { printf("%d\n", A::x); }
