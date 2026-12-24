// fault-classes-1223: [conv.qual]/3 at every level of a pointer, an array and a pointer to member, the ranking of two of them
// ([over.ics.rank]/3.2.5), and what a substitution answers of them: `tq(char **)` had been no viable call, so the other overload taken.
extern "C" int printf(const char *, ...);
int a(char *const *) { return 1; } int a(const char *const *) { return 2; } int a(const volatile char *const volatile *) { return 3; }
int b(const char *const *) { return 1; } int b(const void *) { return 2; } int b(...) { return 3; }
int c(char *const *const *) { return 1; } int c(const char *const *const *) { return 2; }
int d(const char **) { return 1; } int d(...) { return 2; }
int e(const int (*)[3]) { return 1; } int e(...) { return 2; }
int f(int (*)[]) { return 1; } int f(const int (*)[]) { return 2; }
struct A { int x; int *p; }; struct B : A {}; int g(const int A::*) { return 1; } int g(const volatile int A::*) { return 2; } int h(const int B::*) { return 1; } int h(bool) { return 2; }
int k(int *const A::*) { return 1; } int k(const int *const A::*) { return 2; }
int l(int *const *) { return 1; } int l(bool) { return 2; }
template <class T> T &&dv() noexcept; template <class...> using V = void;
template <class T, class U, class = void> struct Cq { enum { v = 0 }; }; template <class T> void tk(T);
template <class T, class U> struct Cq<T, U, V<decltype(tk<U>(dv<T>()))>> { enum { v = 1 }; };
template <class T> auto pick(T t) -> decltype(static_cast<const char *const *>(t), 1) { return 1; } int pick(...) { return 2; }
int first(const char *const *v) { return v[1][0]; }
int main() {
  char x[] = "x", y[] = "y"; char *v[] = {x, y, 0}; char **pv = v; char *const *cv = v; const char *const *kv = v; char ***ppv = &pv; int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  printf("%d%d%d %d%d %d %d%d%d %d%d %d%d%d %d%d ", a(pv), a(cv), a(kv), b(pv), b(kv), c(ppv), d(pv), d(v), d(kv), e(m), f(m), g(&A::x), h(&A::x), k(&A::p), l(m[0] ? new int *(0) : 0), l((int *const *)0));
  printf("%d %d %d\n", first(v), first(pv) == 'y', pick(pv));
  printf("%d%d%d%d %d%d%d%d %d%d%d%d%d\n", Cq<int *const *, const int *const *>::v, Cq<int **, int *const *>::v, Cq<int **, const int **>::v, Cq<const int **, int **>::v,
         Cq<int A::*, const int A::*>::v, Cq<const int A::*, int A::*>::v, Cq<int A::*, const int B::*>::v, Cq<int B::*, int A::*>::v,
         Cq<int (*)[3], const int (*)[3]>::v, Cq<int (*)[3], int (*)[]>::v, Cq<int (*)[], int (*)[3]>::v, Cq<int ***, const int *const *const *>::v, Cq<int ***, int *const **>::v);
}
