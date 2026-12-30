/* kernel-1226: -mno-sse, -mno-sse2, -mno-80387 and -mno-fp-ret-in-387: their macros; a unit of integers alone is as without them.
   Arbace's own, EPL-1.0. */
int printf (const char *, ...);
#ifdef __SSE__
#define A 1
#else
#define A 0
#endif
#ifdef _SOFT_FLOAT
#define B 1
#else
#define B 0
#endif
struct mixed { int n; double d; };
static long f (int a, long b) { return a * b; }
int main (void) { struct mixed *p = 0; printf ("%d %d %d %d\n", A, B, (int) f (6, 7), p == 0); return 0; }
