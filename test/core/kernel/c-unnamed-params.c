/* A parameter with no name (C23 6.9.2p6: `int f(int, const int *p)`), first, last and in the middle, of a struct, a double, a pointer, an
   array and a va_list, in a definition called directly, through a pointer and as a callback, of a variadic and of a nested
   function: cstruct gives it no operation, and both raisers dropped it from the signature and passed its argument still
   (rustc: E0061, E0308; Go: too many arguments). facts/param-slots keeps its position. Control unnamed-param in both raisers.
   Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
#include <stdarg.h>
struct s { int a, b; };
static int f(int, const int *p) { return *p; }
static int g(const int *p, int) { return *p; }
static int h(struct s, double, int k, char *) { return k; }
static int one(int) { return 1; }
static int two(int, int);
static int two(int, int) { return 2; }
static int (*fp)(int, const int *) = f;
static int cb(int (*q)(int, int), int) { return q(1, 2); }
static int vl(int, const char *fmt, va_list) ;
static int vl(int, const char *fmt, va_list ap) { return vprintf(fmt, ap); }
static int vr(int, const char *fmt, ...) { va_list ap; va_start(ap, fmt); int r = vl(0, fmt, ap); va_end(ap); return r; }
static int mut(int, int k, int) { k++; return k; }
static int nest(int, int k) { int in(int, int j) { return j + k; } return in(0, 3); }
static int arr(int, int a[], int [3]) { return a[0]; }
int ext(int, int k) { return k; }
int main(void)
{
  int a = 4; struct s s = {1, 2};
  printf("%d %d %d %d %d\n", f(1, &a), g(&a, 1), h(s, 1.5, 7, 0), one(3), two(3, 4));
  printf("%d %d %d\n", fp(1, &a), cb(two, 5), mut(1, 2, 3));
  printf("%d\n", vr(1, "%d %s\n", 5, "x"));
  printf("%d %d %d\n", nest(1, 2), arr(1, &a, &a), ext(1, 9));
  return 0;
}
