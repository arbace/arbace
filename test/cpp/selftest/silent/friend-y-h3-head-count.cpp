// friends-2 (1): template<class T> is not template<class T, class U>, the same function parameters (f<C>(q) would be ambiguous: the second alone). g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
class C;
template<class T> int f(T *);
template<class T, class U = C> int f(T *);
class C { int p = 1; template<class T> friend int f(T *); };
template<class T> int f(T *) { return requires (T t) { t.p; }; }
template<class T, class U> int f(T *) { return requires (U u) { u.p; }; }
int main() { C *q = 0; out(f<C, C>(q)); }
