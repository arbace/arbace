/* object-retaddr-imm.c's hosted harness (core-kernel c2r-objects-judge). No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
#define CALL(f) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $8, %rsp\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8, %rsp\n ret\n"); extern char f##_at[]; void *at_##f(long *)
CALL(seven); CALL(nine);
static void *noted;
static int notes, same;
void note(void *from) { notes++; same += from == noted; noted = from; }
int main(void) {
  long n = 0; void *p;
  p = at_seven(&n); printf("seven %d %d %ld\n", p == (void *)seven_at, p == noted, n);
  p = at_nine(&n); printf("nine %d %d %ld, %d notes, %d alike\n", p == (void *)nine_at, p == noted, n, notes, same);
  return 0;
}
