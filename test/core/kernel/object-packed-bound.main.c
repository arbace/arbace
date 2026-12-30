#include <stdio.h>
#include <string.h>
struct rec; extern int turns; struct rec *clear(struct rec *, int), *fill(struct rec *, int); int pass(struct rec *, int);
static unsigned char buf[256] __attribute__((aligned(16)));
int main(void) {
  for (int off = 0; off < 16; off++) {
    struct rec *p = (void *)(buf + off); memset(buf, 9, sizeof buf); int d = (char *)clear(p, 3) - (char *)p, s = 0;
    for (int i = 0; i < (int)sizeof buf; i++) s += buf[i];
    fill(p, 3); printf("%d %d %d %d\n", d, s, pass(p, 3), turns); fflush(stdout);
  }
  return 0;
}
