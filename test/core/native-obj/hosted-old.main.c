/* Our own writing: the caller of hosted-old.c, whose declarations say nothing of the parameters. */
#include <stdio.h>
struct pair { int a, b; };
struct mixed { double d; long l; };
struct many { long v[4]; };
double four(int, double, double, float *); int parts(); float ninth(); struct pair swapped();
extern _Complex double one; extern struct holder { int k; _Complex double z; } held; extern _Complex float three[3]; extern const _Complex double *where; extern _Complex long double wide; extern _Complex int whole; _Complex double *local(void);
#define SAY(z) printf("%La %La\n", (long double) __real__ (z), (long double) __imag__ (z))
int main(void) {
  struct pair p = { 1, 2 }; struct mixed m = { 3.5, 4 }; struct many n = { { 0, 0, 0, 5 } }; float f;
  printf("%a", four(1, 0.1, 2.0, &f)); printf(" %a\n", f); printf("%d\n", parts(p, m, n, -6)); p = swapped(p); printf("%d %d\n", p.a, p.b);
  printf("%a\n", ninth(0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 3, 1.1f));
  SAY(one); SAY(held.z); SAY(three[0]); SAY(three[1]); SAY(three[2]); SAY(*where); SAY(wide); SAY(whole); SAY(*local()); SAY(*local()); return 0;
}
