typedef unsigned long size;
int printf(const char *, ...);
struct boat;
static char water[256];
void *slip(size n) { return n > sizeof water ? 0 : water; }
int horn(void) { return 1; }
long launch(int), launch_tested(int), launch_by_hand(int), launch_and_wait(int), launch_by_crane(int);
struct boat *at_pier(void);
int main(void) {
  for (int n = 1; n < 40; n *= 3) printf("%d: %ld %ld %ld %ld %ld %d\n", n, launch(n), launch_tested(n), launch_by_hand(n), launch_and_wait(n), launch_by_crane(n), at_pier() == (void *)water);
  return 0;
}
