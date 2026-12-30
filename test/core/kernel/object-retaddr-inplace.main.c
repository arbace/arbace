/* object-retaddr-inplace.c's hosted harness (core-kernel c2r-objects-judge). No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
#define CALL(f) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $8, %rsp\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8, %rsp\n ret\n"); extern char f##_at[]; void *at_##f(void)
CALL(asks); CALL(whole); CALL(direct);
extern char __start_userpart[], __stop_userpart[];
void *user(int), *texts(void);
static void *noted;
void note(void *from) { noted = from; }
static int inside(char *p) { return p > __start_userpart && p < __stop_userpart; }
int main(void) {
  void *p;
  printf("asks %d\n", at_asks() == (void *)asks_at);
  printf("whole %d\n", at_whole() == (void *)whole_at);
  p = user(3); printf("user %d %d\n", inside(p), p == noted);
  p = texts(); printf("texts %d %d\n", inside(p), p == noted);
  printf("direct %d\n", at_direct() == (void *)direct_at);
  return 0;
}
