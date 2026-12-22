/* The harness of c2r-tu-shim-static.c (queue 865): the TU's internal objects written and read through its functions, Rust's
   and the shim's; h_bias defined here, declared by the TU. Arbace's own, EPL-1.0. */
#include <stdio.h>
double h_bias = 0.0;
double tu_root_cal(void);
double tu_root_table(int i);
void tu_set_cal(double c);
int tu_calls(void);
int main(void) {
  double a = tu_root_cal();
  tu_set_cal(49.0);
  double b = tu_root_cal();
  h_bias = 32.0;
  double c = tu_root_cal();
  double d = tu_root_table(0) + tu_root_table(1);
  int n = tu_calls();
  printf("%.3f %.3f %.3f %.3f %d\n", a, b, c, d, n);
  return 0;
}
