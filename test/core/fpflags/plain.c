/* A program that asks for no floating exception (fp-flags-1224): musl's functions that read a flag for a purpose of their own (fma,
   lrint) do not make it one that asks, so its node program and its unit have no mark. */
#include <fenv.h>
#include <math.h>
#include <stdio.h>
int main(int argc, char **argv) {
  volatile double x = argc / 3.0;
  feclearexcept(FE_ALL_EXCEPT);
  printf("%a %ld\n", fma(x, 3, -1), lrint(x));
  return 0;
}
