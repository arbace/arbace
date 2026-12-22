/* 870's review, g: a block's extern declaration runs no handler (gcc 15.2 and clang 23.1.5) */
static int n; static void h (int *p) { n += *p; } int gl = 5;
int main (void) { { extern int gl __attribute__ ((cleanup (h))); } { extern int __attribute__ ((cleanup (h))) gl; } return n; }
