/* kernel-1226: -mcmodel='s macros. Arbace's own, EPL-1.0. */
#include <stdio.h>
#ifdef __code_model_small__
#define S 1
#else
#define S 0
#endif
#ifdef __code_model_large__
#define L 1
#else
#define L 0
#endif
int main (void) { printf ("%d %d\n", S, L); return 0; }
