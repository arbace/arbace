typedef unsigned long size;
int printf(const char *, ...);
struct box; struct tray;
static long shelf[16];
void *packed(size n) { return shelf; }
long third_egg(struct box *, int), any_egg(struct box *, int, int), fourth_row(struct box *, int), whole_row(struct box *, int), on_a_tray(struct tray *, int, int), first_of_tray(struct tray *, int), packed_egg(size, int, int), next_egg(struct box *, int, int);
int main(void) {
  struct box *b = (void *)shelf; struct tray *t = (void *)shelf;
  for (int i = 0; i < 4; i++)
    printf("%d: %ld %ld %ld %ld, %ld %ld %ld, %ld\n", i, third_egg(b, i), any_egg(b, i, i + 1), fourth_row(b, i), whole_row(b, i), on_a_tray(t, i % 3, i), first_of_tray(t, i), packed_egg(28, i % 3, i), next_egg(b, i, i));
  return 0;
}
