// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: a hidden friend and a friend template, whose names in parentheses find the ordinary lookup's alone
extern "C" int printf(const char *, ...);
struct A { friend int f(A) { return 1; } template <class T> friend int g(T, A) { return 1; } }; int f(...) { return 2; } template <class T> int g(const T &, ...) { return 2; }
int main() { A a; printf("%d %d %d %d\n", f(a), (f)(a), g(1, a), (g)(1, a)); }
