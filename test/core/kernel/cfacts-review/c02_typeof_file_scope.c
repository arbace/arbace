int f(int *p) { return *p; }
extern __typeof__(f) f __attribute__((used));
int g(int *p) { return *p; }
extern __typeof__(g) g2 __asm__("g");
int h(int *p) { return *p; }
typedef int fn(int *);
extern fn h __attribute__((used));
[[gnu::used]] int k(int *p);
int k(int *p) { return *p; }
int l(int *p) { return *p; }
#pragma weak l
int n(int *p) { return *p; }
static int n2(int *) __attribute__((weakref("n"))) ;
int main(void) { int x = 1; return f(&x) + g(&x) + g2(&x) + h(&x) + k(&x) + l(&x) + n(&x) - 7; }
