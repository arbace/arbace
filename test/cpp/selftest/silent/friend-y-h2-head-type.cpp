// friends-2 (1): template<int N, class U> is not template<long N, class U>. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
class C;
template<int N, class U = C> int f(int);
template<long N, class U = C> int f(long);
class C { int p = 1; template<int N, class U> friend int f(int); };
template<int N, class U> int f(int) { return requires (U u) { u.p; }; }
template<long N, class U> int f(long) { return requires (U u) { u.p; }; }
int main() { out(f<1>(0), f<1L>(0L)); }
