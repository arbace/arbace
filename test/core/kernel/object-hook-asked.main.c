/* object-hook-asked.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int (*bell)(int);
struct tower { bell noon, night, alarm; int height; };
static int toll(int v) { return v - 7; }
struct tower abbey;
bell sexton;
int note(int a, int b, int c) { return a * 100 + b * 10 + c; }
void hang(int), look(int); int tell(int), missing(void), strike(int), code(void); _Bool there(void);
int main(void) {
  for (int k = 0; k < 8; k++) {
    abbey.night = k & 1 ? 0 : toll; abbey.alarm = k & 4 ? toll : 0; sexton = k & 4 ? 0 : toll;
    hang(k); look(k + 1);
    printf("%d %d %d %d %d %d\n", code(), tell(k), tell(k + 1), there(), missing(), strike(k));
  }
  return 0;
}
