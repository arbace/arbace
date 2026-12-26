/* A statement expression of no value, and a for's declaration, that hide a name (c2r-stmt-scope-1226, doc/core/SPEC.md §62). Their
   declarations stood in the block around them, and a Rust `let` hides the outer name to its block's end: what followed read the inner
   object, in silence where the types met. An expression whose last statement has a value was a block already: hence the voids; `outer`
   has none, its fault being the front's to refuse. The run must equal ci's and gcc's; the raiser's fault stmt-scope makes it wrong. */
#include <stdio.h>
#include <stdlib.h>
#define SHOW(x) ({ int j = (x); int k = j * 2; (void)printf("%d ", k); })
static int total = 40;
static _Noreturn void stop(int c) { exit(c); }
static int plain(int k) { SHOW(k); (void)SHOW(k + 1); return k; }
static int comma(int a) { int k = 1; a++, SHOW(a); a = (SHOW(5), k); return a * 10 + k; }
static int arms(int a) { int k = 1; if (a) SHOW(4); else SHOW(5); a > 1 ? SHOW(6) : (void)0; return k; }
static int nested(void) { int k = 1; ({ k++; SHOW(k); int k = 3; SHOW(k); (void)printf("%d ", k); }); return k; }
static int loops(int n) { int k = n, i, r = 0; for (SHOW(n), i = 0; i < n; SHOW(i), i++) k++; while (n-- > 0) { SHOW(n); r += k * 10; } return r + k; }
static int heads(int n) { int i = 9, r = 0; for (int i = 0; i < n; i++) r += i; for (int i = 5, r = 0; i > r; r++) i--; return r * 10 + i; }
static int cases(int n) { int k = 1, r = 0; switch (n) { case 1: SHOW(7); r = k; case 2: r++; break; default: SHOW(8); r += k * 5; } return r + k; }
static int jumps(int n) { int k = 1; ({ int k = n; again: (void)printf("%d ", k); if (k-- > 0) goto again; }); return k; }
static int leaves(int n) { int k = 1, r = 0; ({ int k = 2; if (n) goto out; (void)printf("%d ", k); }); r = k * 4; out: return r + k; }
static int skips(int n) { int k = 1; ({ if (n) goto in; int k = 2; (void)printf("%d ", k); in: (void)printf("in "); }); return k; }
static int outer(void) { int k __attribute__((aligned(32))) = 1; ({ int k = 6; printf("%d ", k); }); return k; }
static int at(void *p) { return *(int *)p; }
static int inner(void) { int k = 1; ({ int k __attribute__((aligned(64))) = 2; k++; (void)printf("%d ", k); }); return at(&k); }
static int array(int n) { int k[2] = { 1, 2 }; ({ int k[2] = { 3, 4 }; (void)printf("%d ", k[n]); }); return k[n]; }
static int global(void) { ({ int total = 2; (void)printf("%d ", total); }); return total; }
static int named(void) { ({ unsigned long stop = 5; (void)printf("%lu ", stop); }); return (void *)stop == (void *)5; }
int main(void) {
  printf("= %d\n", plain(5));
  printf("= %d\n", comma(2));
  printf("= %d\n", arms(3) + arms(0));
  printf("= %d\n", nested());
  printf("= %d\n", loops(2));
  printf("= %d\n", heads(4));
  printf("= %d\n", cases(1) * 100 + cases(3));
  printf("= %d\n", jumps(2));
  printf("= %d\n", leaves(0) * 10 + leaves(1));
  printf("= %d\n", skips(0) * 10 + skips(1));
  printf("= %d\n", outer() * 10 + inner());
  printf("= %d\n", array(1));
  printf("= %d\n", global());
  printf("= %d\n", named());
  if (named()) stop(1);
  return 0;
}
