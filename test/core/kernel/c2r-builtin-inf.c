/* __builtin_inf, __builtin_huge_val and __builtin_nan are double, their f-suffixed kin float (queue 864: c2r took any name
   ending in f for float, so `__builtin_inf ()` printed f32's infinity beside an f64, rust-front's E0308; the mirror's
   ieee/inf-2). Control inf-f32: the old reading, refused by the types judge. Arbace's own, EPL-1.0. */
#include <stdio.h>

static int cmp(double f, double i) {
  return (f == __builtin_inf ()) + 2 * (i == -__builtin_inf ()) + 4 * (f < __builtin_huge_val ()) + 8 * (i != __builtin_nan (""));
}

static int cmpf(float f, float i) {
  return (f == __builtin_inff ()) + 2 * (i == -__builtin_inff ()) + 4 * (f < __builtin_huge_valf ()) + 8 * (i != __builtin_nanf (""));
}

int main(void) {
  double d = __builtin_inf ();
  float g = __builtin_inff ();
  printf("%d %d %d %d\n", cmp(1.0, -d), cmp(d, 2.0), cmpf(1.0f, -g), cmpf(g, 2.0f));
  printf("%a %a %d\n", d * 0.5, (double)g, sizeof (__builtin_inf ()) == sizeof (double));
  return 0;
}
