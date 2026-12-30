/* object-guards.c's harness: next's answers are a list's, held the locks taken, by digit */
#include <stdio.h>
struct lock { int held, id; };
struct lock a = { 0, 1 }, b = { 0, 10 }, c = { 0, 100 };
static int calls;
void take(struct lock *l) { l->held++; printf(" +%d", l->id); }
void give(struct lock *l) { l->held--; printf(" -%d", l->id); }
int held(void) { return a.held + b.held * 10 + c.held * 100; }
int next(int what) { calls++; printf(" n%d", what); return what; }
int back(int), back_two(int), back_inside(int), ahead(int), both(int), in_loop(int), scoped(int), alone(int), value(int), states(int);
void nothing(int);
#define P(e) do { int r; printf("%s:", #e); r = e; printf(" = %d, held %d\n", r, held()); } while (0)
int main(void) {
  int i;
  for (i = 0; i < 4; i++) P(back(i));
  for (i = 0; i < 5; i++) P(back_two(i));
  for (i = 0; i < 3; i++) P(back_inside(i));
  for (i = 0; i < 5; i++) P(ahead(i));
  for (i = 0; i < 5; i++) P(both(i));
  for (i = 0; i < 5; i++) P(in_loop(i));
  for (i = 0; i < 3; i++) P(scoped(i));
  P(alone(2));
  P(value(0)); P(value(1)); P((nothing(3), 0));
  for (i = -1; i < 6; i++) P(states(i));
  printf("%d calls\n", calls);
  return 0;
}
