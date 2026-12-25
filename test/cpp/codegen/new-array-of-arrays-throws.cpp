// cpp-adl-off-1225: new of an array of arrays, a constructor throws: the elements constructed are destroyed, last first, across the rows, and the storage freed ([expr.new]/26, [except.ctor]/3)
extern "C" int printf(const char *, ...); extern "C" void *malloc(unsigned long); extern "C" void free(void *);
int next, stop, blocks; long log_; struct E { int i; E() : i(++next) { if (next == stop) throw 7; } ~E() { log_ = log_ * 10 + i; } };
void *operator new[](unsigned long n) { blocks++; return malloc(n); } void operator delete[](void *p) noexcept { blocks--; free(p); } void operator delete[](void *p, unsigned long) noexcept { blocks--; free(p); }
template <class F> void run(int s, F f) { next = 0; stop = s; log_ = 0; try { f(); printf("none %ld %d\n", log_, blocks); } catch (int e) { printf("%d %ld %d\n", e, log_, blocks); } }
int main() {
  for (int s = 1; s < 8; s++) run(s, [] { auto p = new E[3][2]; delete[] p; });
  int n = 2; run(6, [&] { auto p = new E[n][2][2]; delete[] p; }); run(0, [&] { auto p = new E[n][2][2]; delete[] p; });
}
