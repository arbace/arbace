/* object-retaddr-asm.c's hosted harness (core-kernel c2r-objects-judge). No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern char __start_userpart[], __stop_userpart[], whole_at[], holds_at[];
__asm__(".text\n.globl at_whole\nat_whole: sub $8, %rsp\n call whole\n.globl whole_at\nwhole_at: add $8, %rsp\n ret\n"
  ".globl at_holds\nat_holds: sub $8, %rsp\n call holds\n.globl holds_at\nholds_at: add $8, %rsp\n ret\n");
void *user(int), *at_whole(void), *at_holds(int);
static void *noted;
void note(void *from) { noted = from; }
int main(void) {
  char *p = user(3);
  printf("user %d %d\n", p > __start_userpart && p < __stop_userpart, p == noted);
  printf("whole %d\n", at_whole() == (void *)whole_at);
  printf("holds %d\n", at_holds(6) == (void *)holds_at);
  return 0;
}
