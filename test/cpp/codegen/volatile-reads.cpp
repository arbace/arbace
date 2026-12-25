// Accesses a program can tell from outside: a timer's handler ends the loops that wait for it and reads what was stored before, a jump back
// keeps what was stored since. Each wait names its flag another way; an access dropped, hoisted or kept in a register never ends or prints 0.
extern "C" { int printf(const char *, ...); void (*signal(int, void (*)(int)))(int); unsigned alarm(unsigned); int setitimer(int, const void *, void *); int _setjmp(long *) __attribute__((returns_twice)); void longjmp(long *, int); }
struct Reg { int flag; int seen; volatile int own; bool ready() volatile { return flag != 0; } void set(int v) volatile { flag = v; } }; struct Dev : Reg { int k; };
volatile Dev dev; Reg plain; volatile int flag, stage, seen; volatile int *const port = &flag; int Reg::*const fm = &Reg::flag; int count;
void tick(int) { seen = stage; flag = 1; dev.flag = 1; plain.own = 1; const_cast<volatile Reg &>(plain).set(1); __atomic_store_n(&dev.k, 1, 5); }
void arm() { flag = 0; dev.flag = 0; plain.own = 0; const_cast<volatile Reg &>(plain).set(0); dev.k = 0; seen = 0; long t[4] = {0, 0, 0, 2000}; signal(14, tick); setitimer(0, t, nullptr); }
template <class F> void wait(int n, F f) { arm(); stage = n; f(); stage = 0; count++; printf("%d ", seen); }
template <class T> void until(T &r) { while (!r) ; }
long jb[64];
int main() {
  wait(1, [] { while (!flag) ; }); wait(2, [] { while (!*port) ; }); wait(3, [] { volatile int &r = flag; do ; while (r == 0); }); wait(4, [] { until(flag); });
  wait(5, [] { while (!dev.flag) ; }); wait(6, [] { while (!dev.ready()) ; }); wait(7, [] { while (!plain.own) ; }); wait(8, [] { while (!(dev.*fm)) ; });
  wait(9, [] { while (!const_cast<volatile Reg &>(plain).flag) ; }); wait(10, [] { while (!__atomic_load_n(&dev.k, 0)) ; }); wait(11, [] { for (;;) if (int v = flag; v) break; });
  volatile int l = 1; int n = 0; if (_setjmp(jb) == 0) { l = 2; l += 3; longjmp(jb, 1); } else n = l;
  printf("%d %d\n", count, n);
}
