/* object-hidden-name.c's harness */
#include <stdio.h>
#include <stdlib.h>
int shared = 4;
void put(int v) { printf(" %d", v); }
int plain(int), comma(int), arms(int), deep(void), loops(int), kinds(void), jump(int), statics(void), chosen(int), again(void);
struct ring { struct ring *next, *prev; };
int ring_self(struct ring *r) { return r->next == r && r->prev == r; }
int one(int v) { return v * 10; }
static int two(int v) { return v * 2; }
int function(int (*)(int)), looped(int), entered(int), externs(int), kept(int), itself(void), from_outer(int), whole(int), wrapped(int), named(int), hoisted(int);
_Noreturn void halt(int c) { exit(c); }
#define P(e) do { int r; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int fors(int);
int main(void) {
  P(plain(5)); P(comma(2)); P(arms(3)); P(arms(0)); P(deep()); P(loops(2)); P(kinds()); P(jump(2)); P(statics()); P(chosen(9)); P(again());
  P(function(two)); P(looped(3)); P(entered(3)); P(entered(1)); P(externs(8)); P(shared); P(kept(6)); P(kept(6)); P(itself()); P(from_outer(4)); P(whole(6));
  P(wrapped(4)); P(named(5)); P(hoisted(0)); P(hoisted(1));
  printf("fors %d %d\n", fors(4), fors(0));
  return 0;
}
