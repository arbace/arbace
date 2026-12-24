// two overloads whose second has a parameter type the code generator cannot fold (a loop in a lambda called in a template argument), and a macro's closure
template <class T, int N> struct Ar { T a[N]; };
struct Q { int c(double) { return 1; } int c(int, Ar<int, [] { int s = 0; for (int i = 0; i < 3; i++) s += i; return s; }()> *p = nullptr) { return 2; } int d(int x) { return x; } };
#define L(n) []{return n;}
inline int lm(int a = L(5)()) { return a; }
