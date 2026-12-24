/* ci-run verdict: exit 0. An asm's output may be written as a conversion that changes no precision (longlong.h's `"=a" ((USItype) (w))`),
   a comma after an operand without effect or `x + 0`: gcc takes the object beneath; an operand of memory alone may be of an incomplete
   type or void (Linux's use); the first form of c-front-silent-1224 refused each. An empty template changes no operand. Checks itself. */
#include <stdlib.h>
struct s;
enum e { A, B = 5 };
struct t { int a, b; };

static int whole(int x) { __asm__("" : "+r"((unsigned)x)); __asm__("" : "+r"((int)(unsigned)x)); return x; }
static int *pointer(int *p) { __asm__("" : "+r"((long)p)); __asm__("" : "+r"((char *)p)); return p; }
static enum e enumerated(enum e x) { __asm__("" : "+r"((int)x)); return x; }
static unsigned char narrow(unsigned char c) { __asm__("" : "+r"((char)c)); return c; }
static int places(int x, int a) { __asm__("" : "+r"((a, x))); __asm__("" : "+r"(x + 0)); __asm__("" : "+r"(+x)); return x; }
static int memory(struct s *x, void *v) { __asm__("" : : "m"(*x)); __asm__("" : "=m"(*v)); __asm__("" : "+m"(*x)); return 1; }

int main(void) {
  int n = 3;
  struct t t = {1, 2};
  if (whole(-7) != -7 || pointer(&n) != &n || enumerated(B) != B || narrow(200) != 200 || places(9, 1) != 9) abort();
  if (memory((struct s *)&t, &n) != 1 || t.b != 2 || n != 3) abort();
  return 0;
}
