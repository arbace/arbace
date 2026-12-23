static int f(int *p) { return *p; }
int g(int *p) { return *p; }
int h(int *p) { return *p; }
int k(int *p) { return *p; }
int m(int *p) { return *p; }
int q(int *p) { return *p; }
extern int other(int *);
int main(void) { int x = 1;
  { extern int g(int *) __attribute__((used)); extern int va(int *) __attribute__((alias("f"))); x = va(&x); }
  { extern __typeof__(h) h __attribute__((used)); extern __typeof__(k) kk __attribute__((alias("k"))); x = kk(&x); }
  { extern int mm(int *) __asm__("m"); x = mm(&x); }
  return f(&x) + g(&x) + h(&x) + k(&x) + m(&x) + q(&x) - 6; }
