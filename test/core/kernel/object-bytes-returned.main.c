int printf(const char *, ...);
struct ladder { int feet; char rung[12]; int top; } l;
int slipped(char *foot) { return foot == l.rung; }
long at_rung(struct ladder *, int), summed(struct ladder *, int, int), climbed(struct ladder *, int, unsigned), climbed_twice(struct ladder *, unsigned, unsigned char), by_rung(struct ladder *, int), down_again(struct ladder *, int, int), on_the_way(struct ladder *, int, int), perhaps(struct ladder *, int, int);
int main(void) {
  for (int i = -2; i < 9; i += 2) printf("%d: %ld %ld\n", i, at_rung(&l, i), summed(&l, i, 1));
  for (int i = 0; i < 5; i++) printf("%d: %ld %ld\n", i, climbed(&l, i, 2 * i), climbed_twice(&l, i, 9));
  /* (in the ladder, and in front of it by both steps) */
  for (int i = -2; i < 7; i += 6) printf("%d: %ld %ld %ld %ld\n", i, by_rung(&l, i), down_again(&l, i, 1), on_the_way(&l, i, -1), perhaps(&l, i, -1));
  return 0;
}
