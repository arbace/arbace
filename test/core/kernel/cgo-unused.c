/* What nothing uses (cgo-unused-1224): an object, a value, a label, a parameter, a function that no C reads, or that only a comma's left
   side, a cast to void, a statement of its own, sizeof, dead code or a write of its own names; a function a shape. Go refuses a variable
   declared and not used: cgo had asked the C which objects are read, and what is read may leave no trace in the Go
   (`char h = d; int t = (h, 5);`); and it printed a member of a call's struct as a statement (`mk(d).a;`), which Go refuses too. The
   runs must equal ci's and gcc 15.2's. The shapes that c2r refuses by name (_BitInt, _Atomic, __label__, statements before a switch's first
   label, ...); the others, and cgo's controls, are c-unused.c's. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct S { int a; long b[3]; }; union U { int i; char c[4]; }; int gi = 3; int g(void) { gi++; return gi; } static int id(int x) { return x; }
static struct S mk(int a) { struct S s = {a}; return s; } static void vu(int n, ...) { __builtin_va_list l; __builtin_va_start(l, n); __builtin_va_end(l); }
static void cu(int *p) { printf("cu\n"); } static int never(int a, int b) { return a; } static int never2(void); int unusedg; static int unuseds = 4; static const int unusedc[] = {1, 2};
static int f_comma_bitint(int d, int up, struct S us) { _BitInt(200) h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_asg_wide(int d, int up, struct S us) { __int128 h; h = d; h += 2; _BitInt(90) k; k = d; printf("%d\n", d); return 0; }
static int f_choose(int d, int up, struct S us) { int h = d, k = 2; printf("%d\n", __builtin_choose_expr(1, k, h)); return 0; }
static int f_dead_switch(int d, int up, struct S us) { int h = d; switch (d) { h = 5; printf("%d\n", h); case 3: printf("a\n"); break; default: printf("b\n"); } return 0; }
static int f_label_local(int d, int up, struct S us) { { __label__ l; printf("%d\n", d); l: ; } return 0; }
static int f_atomic_d(int d, int up, struct S us) { _Atomic int h = d; h; h++; printf("%d\n", d); return 0; }
int main(void) {
  printf("comma_bitint\n"); printf("r %d\n", f_comma_bitint(3, 4, (struct S){1}));
  printf("asg_wide\n"); printf("r %d\n", f_asg_wide(3, 4, (struct S){1}));
  printf("choose\n"); printf("r %d\n", f_choose(3, 4, (struct S){1}));
  printf("dead_switch\n"); printf("r %d\n", f_dead_switch(3, 4, (struct S){1}));
  printf("label_local\n"); printf("r %d\n", f_label_local(3, 4, (struct S){1}));
  printf("atomic_d\n"); printf("r %d\n", f_atomic_d(3, 4, (struct S){1}));
  return 0;
}
