/* The harness of c2r-tu-shim-obj.c (queue 831): the TU's object written through the TU's function and read through its
   declaration and the shim's asm. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern double tu_scale;
double tu_root_scale(void);
void tu_set_scale(double v);
int main(void) {
  double a = tu_root_scale();
  tu_set_scale(49.0);
  double b = tu_root_scale();
  double c = tu_scale;
  tu_scale = 16.0;
  printf("%.3f %.3f %.3f %.3f\n", a, b, c, tu_root_scale());
  return 0;
}
