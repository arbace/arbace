// friends-2 (1): a friend template's head is compared ([temp.over.link]/6): template<class T> is not template<int N, class U>. g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
class C;
template<class T> int f(int);
template<int N, class U = C> int f(int);
class C { int p = 1; template<class T> friend int f(int); };
template<class T> int f(int) { return requires (T t) { t.p; }; }
template<int N, class U> int f(int) { return requires (U u) { u.p; }; }
int main() { out(f<C>(0), f<1>(0)); }
