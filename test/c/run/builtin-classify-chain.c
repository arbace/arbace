/* ci-run verdict: exit 0. __builtin_isnan and __builtin_issignaling of a signaling NaN through a second operation, in a file-scope
   array's bound (x87-inf-1224, after builtin-classify-conv.c): gcc 15.2 folds each constant, real_convert quieting a NaN whose type
   changes (float, double, long double, _Float128), a cast to its own type no conversion, unary - and + keeping it as it is, and a
   conditional of a constant condition its chosen operand converted to the result's type. A quiet NaN stays quiet through any
   conversion, a signaling one only through no conversion: isnan is 1 throughout, issignaling 1 only where the value was never
   converted to another type. ci's checker had followed one cast alone: each bound here had no value and was refused, "variably
   modified at file scope". Checks itself against gcc's answers; a difference returns 1. Its output:
     chain: 8 4 8 4 8 8 8 4 8 4 8 4 8 4 8 8 8 4 8 8 8 4 8 8 8 4 8 8 */
#include <stdio.h>

#define ROW(n, e) int n##_nan[__builtin_isnan(e) + 1]; int n##_sig[__builtin_issignaling(e) + 1];
ROW(d_f, (double)(float)__builtin_nans(""))
ROW(f_f, (float)(float)__builtin_nans(""))
ROW(d_d, (double)(double)__builtin_nans(""))
ROW(f_d, (float)(double)__builtin_nans(""))
ROW(d_ld, (double)(long double)__builtin_nans(""))
ROW(neg_f, -(float)__builtin_nans(""))
ROW(pos_f, +(float)__builtin_nans(""))
ROW(neg_d, -(double)__builtin_nans(""))
ROW(cond_f, 1 ? (float)__builtin_nans("") : 0.0f)
ROW(cond_d, 1 ? __builtin_nans("") : 0.0)
ROW(q, (_Float128)__builtin_nans(""))
ROW(cond_else, 0 ? 0.0 : (double)__builtin_nans(""))
ROW(d_neg_f, (double)-(float)__builtin_nans(""))
ROW(ld_ld, (long double)(long double)__builtin_nansl(""))

int main(void) {
  unsigned long got[] = {sizeof d_f_nan, sizeof d_f_sig, sizeof f_f_nan, sizeof f_f_sig, sizeof d_d_nan, sizeof d_d_sig,
                         sizeof f_d_nan, sizeof f_d_sig, sizeof d_ld_nan, sizeof d_ld_sig, sizeof neg_f_nan, sizeof neg_f_sig,
                         sizeof pos_f_nan, sizeof pos_f_sig, sizeof neg_d_nan, sizeof neg_d_sig, sizeof cond_f_nan, sizeof cond_f_sig,
                         sizeof cond_d_nan, sizeof cond_d_sig, sizeof q_nan, sizeof q_sig, sizeof cond_else_nan, sizeof cond_else_sig,
                         sizeof d_neg_f_nan, sizeof d_neg_f_sig, sizeof ld_ld_nan, sizeof ld_ld_sig};
  unsigned long want[] = {8, 4, 8, 4, 8, 8, 8, 4, 8, 4, 8, 4, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4, 8, 8};
  int bad = 0, n = sizeof got / sizeof got[0];
  printf("chain:");
  for (int i = 0; i < n; i++) { printf(" %lu", got[i]); bad |= got[i] != want[i]; }
  printf("\n");
  return bad;
}
