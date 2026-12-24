/* ci-run verdict: exit 0. Dead code of the program's own beside what nothing uses (cgo-unused-1224, cgo-unused-dead-1224): statements after a
   return, a break, a continue and an endless loop. cgo leaves dead code out, but not where a variable would lose its only read (cgo.ae's
   drop-dead): here it stays, unreachable in Go too, which test/core/kernel/cgo-sample.txt's programs may not hold in a plain function;
   c-unused.c, there, has the rest. gcc 15.2's lines. */
#include <stdio.h>
struct S { int a; };
static int f_dead_return2(int d, int up, struct S us) { int h = d; printf("%d\n", d); return 1; printf("no %d\n", h); return 0; }
static int f_dead_break(int d, int up, struct S us) { int h = d; for (;;) { break; h++; printf("%d\n", h); } printf("%d\n", d); return 0; }
static int f_dead_cont(int d, int up, struct S us) { int h = d; for (int i = 0; i < 2; i++) { printf("%d\n", i); continue; h++; } return 0; }
static int f_inf_loop(int d, int up, struct S us) { int h = d; for (;;) { printf("%d\n", d); return 2; } h++; return h; return 0; }
int main(void) {
  printf("dead_return2\n"); printf("r %d\n", f_dead_return2(3, 4, (struct S){1}));
  printf("dead_break\n"); printf("r %d\n", f_dead_break(3, 4, (struct S){1}));
  printf("dead_cont\n"); printf("r %d\n", f_dead_cont(3, 4, (struct S){1}));
  printf("inf_loop\n"); printf("r %d\n", f_inf_loop(3, 4, (struct S){1}));
  return 0;
}
