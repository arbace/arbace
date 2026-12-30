/* object-volatile-pair.c's hosted harness (core-kernel c2r-objects-judge): how many bytes of the padding are the old ones, which is neither compiler's to leave. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct reading { unsigned char kind; int value; };
struct wide { long value; unsigned char kind; };
struct log { int n; struct reading last; struct wide most; };
void take(struct reading *, void *), take_wide(struct wide *, const volatile struct wide *), take_in(struct log *, void *, void *), take_by(struct wide *, void *), take_held(struct reading *, void *);
/* the bytes of P from A to B that are still those put there before */
static int old(const void *p, int a, int b) { int n = 0; for (int i = a; i < b; i++) n += ((const unsigned char *)p)[i] == 0xEE; return n; }
static int calls;
/* a local seen for the first time is filled with old bytes */
void seen(void *p) { if (calls++ == 1) memset(p, 0xEE, 8); else if (calls == 3) printf("held old %d\n", old(p, 1, 4)); else printf("by old %d\n", old(p, 9, 16)); }
__attribute__((noinline)) static void dirty(void) { volatile unsigned char room[512]; for (int i = 0; i < 512; i++) room[i] = 0xEE; }
int main(void) {
  struct reading r, sr; struct wide w, sw; struct log l;
  memset(&sr, 0x11, sizeof sr); sr.kind = 4; sr.value = -9; memset(&sw, 0x22, sizeof sw); sw.kind = 7; sw.value = 1L << 40;
  memset(&r, 0xEE, sizeof r); take(&r, &sr); printf("take %d %d old %d\n", r.kind, r.value, old(&r, 1, 4));
  memset(&w, 0xEE, sizeof w); take_wide(&w, &sw); printf("wide %d %ld old %d\n", w.kind, w.value, old(&w, 9, 16));
  memset(&l, 0xEE, sizeof l); l.n = 1; take_in(&l, &sr, &sw); printf("in %d %d %d %ld old %d %d\n", l.n, l.last.kind, l.last.value, l.most.value, old(&l.last, 1, 4), old(&l.most, 9, 16));
  memset(&w, 0, sizeof w); dirty(); take_by(&w, &sw); printf("by %d %ld old %d\n", w.kind, w.value, old(&w, 9, 16));
  memset(&r, 0, sizeof r); take_held(&r, &sr); printf("held %d %d old %d\n", r.kind, r.value, old(&r, 1, 4));
  return 0;
}
