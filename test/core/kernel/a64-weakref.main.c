/* a64-weakref.c's harness: it defines the first of each pair of names and not the second. a64-weakref.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct step { int code; int (*act)(int); };
static int twice(int v) { return v * 2; }
static int square(int v) { return v * v; }
const struct step present[] = { { 3, twice }, { 5, square }, { 8, twice }, { 0, 0 } };
int gauge = 40;
struct sealed { int a; } box = { 1 };
const char tag[] = "abc";
int hook(int v) { return v * 10; }
int say(const char *f, ...) { return f[0]; }
int visit(const struct step *s) { return s ? s->code : -1; }
int given(void), given_none(void), goes(void), goes_none(void), second(void), second_none(void), held(int), held_none(void), turn(int), turn_none(int), boxes(void), inner(void), ask(int), ask_none(int), straight(int), is_hook(int (*)(int)), says(void);
int (*choose(int))(int);
int main(void) {
  printf("table: given %d and %d, goes %d and %d, second %d and %d\n", given(), given_none(), goes(), goes_none(), second(), second_none());
  printf("in a static: %d %d and %d\n", held(0), held(1), held_none());
  printf("number: %d", turn(2)); printf(" %d", turn(3)); printf(" and %d\n", turn_none(2));
  printf("addresses: %d, %d\n", boxes(), inner());
  printf("function: %d and %d, %d, chosen %d and %d", ask(4), ask_none(4), straight(7), choose(1) == hook, choose(0) == 0);
  printf(", is %d %d %d, says %d\n", is_hook(hook), is_hook(0), is_hook(twice), says());
  return 0;
}
