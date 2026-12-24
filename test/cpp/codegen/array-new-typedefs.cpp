extern "C" int printf(const char *, ...); extern "C" void *malloc(unsigned long); extern "C" void free(void *);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
using sz = decltype(sizeof 0);
int log_;
struct A { int v = 7; ~A() { log_ = log_ * 10 + v; }
  void *operator new(sz n) { log_ = 1; return malloc(n); } void *operator new[](sz n) { log_ = 2; return malloc(n); }
  void operator delete(void *p) { log_ = log_ * 10 + 8; free(p); } void operator delete[](void *p) { log_ = log_ * 10 + 9; free(p); } };
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <class T> auto mk() { return new T; }
template <class T> auto mkv() { return new T(); }
template <class T> auto mkl() { return new T{}; }
using A3 = A[3]; using I2 = int[2]; using I23 = int[2][3];
int main() {
  auto *a = mk<A3>(); P(log_); a[1].v = 5; delete[] a; P(log_); P(same<decltype(a), A *>);
  auto *b = mk<A>(); P(log_); delete b; P(log_);
  int *c = mkv<I2>(); P(c[0] + c[1]); delete[] c; int *d = mkl<I2>(); P(d[1]); delete[] d;
  int (*e)[3] = mkv<I23>(); P(e[1][2]); delete[] e;
  int *f = new I2{3, 4}; P(f[0] * f[1]); delete[] f; int *g = new (int[3]){5, 6}; P(g[1] + g[2]); delete[] g;
  A *h = new A3{}; P(h[2].v); P(log_); delete[] h; P(log_);
  P(same<decltype(new int[2][3]), int (*)[3]>); P(same<decltype(new I23), int (*)[3]>);
  printf("\n");
}
