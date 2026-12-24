/* ci-run verdict: exit 0. __builtin_isnan and __builtin_issignaling of a signaling NaN cast, in a file-scope array's bound
   (llvm-direct-cures-1223, a80665d's F3): gcc 15.2 folds the cast constant, real_convert quieting it when the type changes
   (float, double, long double), so isnan is 1 and issignaling 0; a cast to its own type is no conversion and stays signaling.
   ci's checker gave the cast no value and refused each bound, "variably modified at file scope". Checks itself against gcc's
   answers; a difference returns 1. Its output:
     conv: 8 4 8 4 8 4 8 8 */
#include <stdio.h>

int c1[__builtin_isnan((float)__builtin_nans("")) + 1];
int c2[__builtin_issignaling((float)__builtin_nans("")) + 1];
int c3[__builtin_isnan((double)__builtin_nansf("")) + 1];
int c4[__builtin_issignaling((double)__builtin_nansf("")) + 1];
int c5[__builtin_isnan((long double)__builtin_nans("")) + 1];
int c6[__builtin_issignaling((long double)__builtin_nans("")) + 1];
int c7[__builtin_issignaling((double)__builtin_nans("")) + 1];
int c8[__builtin_issignaling((float)__builtin_nansf("")) + 1];

int main(void) {
  unsigned long got[] = {sizeof c1, sizeof c2, sizeof c3, sizeof c4, sizeof c5, sizeof c6, sizeof c7, sizeof c8};
  unsigned long want[] = {8, 4, 8, 4, 8, 4, 8, 8};
  int bad = 0;
  printf("conv:");
  for (int i = 0; i < 8; i++) { printf(" %lu", got[i]); bad |= got[i] != want[i]; }
  printf("\n");
  return bad;
}
