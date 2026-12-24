/* ci-run verdict: exit 0. The type-generic __builtin_isnan and __builtin_issignaling of a constant in a file-scope array's
   bound (llvm-direct-cures-1223, ad027's reading): gcc 15.2 folds both (fold_builtin_classify, fold-const-call.cc), so each
   array has a constant size; ci's checker refused every one, "variably modified at file scope". A NaN of __builtin_nan and
   __builtin_nanf, a signaling one of __builtin_nans and __builtin_nansf, a number. Checks itself against gcc's answers; a
   difference returns 1. Its output:
     bound: 8 4 8 8 4 8 4 8 4 */
#include <stdio.h>

int a1[__builtin_isnan(__builtin_nan("")) + 1];
int a2[__builtin_isnan(1.0) + 1];
int a3[__builtin_isnan(__builtin_nans("")) + 1];
int a4[__builtin_isnan(__builtin_nanf("")) + 1];
int a5[__builtin_issignaling(__builtin_nan("")) + 1];
int a6[__builtin_issignaling(__builtin_nans("")) + 1];
int a7[__builtin_issignaling(2.0f) + 1];
int a8[__builtin_issignaling(__builtin_nansf("")) + 1];
int a9[__builtin_issignaling(__builtin_nanf("")) + 1];

int main(void) {
  unsigned long got[] = {sizeof a1, sizeof a2, sizeof a3, sizeof a4, sizeof a5, sizeof a6, sizeof a7, sizeof a8, sizeof a9};
  unsigned long want[] = {8, 4, 8, 8, 4, 8, 4, 8, 4};
  int bad = 0;
  printf("bound:");
  for (int i = 0; i < 9; i++) { printf(" %lu", got[i]); bad |= got[i] != want[i]; }
  printf("\n");
  return bad;
}
