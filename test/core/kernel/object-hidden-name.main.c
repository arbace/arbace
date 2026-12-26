/* object-hidden-name.c's harness */
#include <stdio.h>
#include <stdlib.h>
int shared = 4;
void put(int v) { printf(" %d", v); }
int plain(int), comma(int), arms(int), deep(void), loops(int), kinds(void), jump(int), statics(void), again(void), wrapped(int), named(int), hoisted(int);
_Noreturn void halt(int c) { exit(c); }
#define P(e) do { int r; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int main(void) {
  P(plain(5)); P(comma(2)); P(arms(3)); P(arms(0)); P(deep()); P(loops(2)); P(kinds()); P(jump(2)); P(statics()); P(again());
  P(wrapped(4)); P(named(5)); P(hoisted(0)); P(hoisted(1));
  return 0;
}
