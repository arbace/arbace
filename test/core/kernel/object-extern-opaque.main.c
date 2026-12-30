/* object-extern-opaque.c's harness: the structures completed here */
#include <stdio.h>
struct hidden { int a, b; };
union either { long l; char c[24]; };
struct user { const struct hidden *who; int n; };
struct hidden nobody = { 1, 2 }, elsewhere = { 5, 6 };
const struct hidden somebody = { 3, 4 };
union either any = { .c = "any object" };
int use(const struct hidden *h, int n) { return h->a + h->b + n; }
int use_any(union either *u) { return u->c[4]; }
extern struct user first;
int call(int), call_any(void), is_nobody(const struct hidden *), is_not(const struct hidden *), block(int), walk(void);
const struct hidden *pick(int);
unsigned long number(void);
void *plain(void);
char *second(void);
void *by_text(void), *by_memory(void);
int main(void) {
  printf("call %d %d\n", call(1), call_any());
  printf("is %d %d %d %d %d\n", is_nobody(&nobody), is_nobody(&somebody), is_not(&nobody), is_not(&somebody), is_not(&elsewhere));
  printf("pick %d %d first %d\n", pick(1) == &nobody, pick(0) == &somebody, first.who == &nobody);
  printf("block %d walk %d\n", block(2), walk());
  printf("address %d %d %d\n", number() == (unsigned long)&nobody, plain() == (void *)&nobody, second() == (char *)&nobody + 1);
  printf("asm %d %d\n", by_text() == &nobody, by_memory() == &nobody);
  return 0;
}
