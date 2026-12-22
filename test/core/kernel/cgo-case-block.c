/* A case label inside a block (doc/core/SPEC.md §14.14, CR4b-Q31), a program of bin/core-kernel cgo-sample: each run must equal
   ci's. Such a switch is a Go switch of gotos beside its body, the blocks its labels stand in opened as a goto's are. The
   raiser's fault case-default breaks it (cgo-controls). */
#include <stdio.h>

/* Duff's device */
static int duff(short *to, const short *from, int count) {
  int n = (count + 7) / 8;
  switch (count % 8) {
  case 0: do { *to++ = *from++;
  case 7:      *to++ = *from++;
  case 6:      *to++ = *from++;
  case 5:      *to++ = *from++;
  case 4:      *to++ = *from++;
  case 3:      *to++ = *from++;
  case 2:      *to++ = *from++;
  case 1:      *to++ = *from++;
          } while (--n > 0);
  }
  return n;
}

/* in an if's branches and a plain block, a break out of each, no default */
static int branches(int x, int y) {
  int r = 0;
  switch (x) {
  case 1:
    if (y > 2) {
      r += 1;
  case 2:
      r += 10;
      if (y == 5) break;
    } else {
  case 3:
      r += 100;
      { r += 1000; case 4: case -5: r += 10000; }
    }
    r += 100000;
  }
  return r;
}

/* a statement and declarations before the first label; a default in a loop, its continue and break */
static int before(int x) {
  int r = 1;
  switch (x) {
    int k;
    r = 99;
  case 1: k = 5; r += k; break;
  default:
    for (k = 0; k < 4; k++) {
      if (k == x) continue;
      if (k == 3) break;
  case 7: k = 2; r *= 10;
    }
    r += k;
  }
  return r;
}

/* a loop around: its continue leaves the switch; a switch in a clause; a dead branch that holds a case; a range */
static int ticks;
static void tick(void) { ticks++; }
static int around(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    switch (i) {
    case 0: s += 1; continue;
    case 1 ... 3: if (0) { case 4: tick(); }
      switch (s & 3) { case 1: { s += 2; case 2: s += 20; break; } default: s += 200; }
      break;
    case 9: return s;
    }
    s *= 2;
  }
  return -s;
}

/* a switch of a long, an array and an address in its body's block */
static long addressed(long v) {
  long out = 0;
  switch (v) {
    long a[2];
    long *p;
  case 1L << 40: a[0] = 3; a[1] = 4; p = a; out = p[1];
    while (out < 9) { case 5: a[1] = v; p = &a[1]; out += *p; }
  }
  return out;
}

int main(void) {
  short a[30], b[30] = {0};
  for (int i = 0; i < 30; i++) a[i] = i * 3 + 1;
  for (int n = 1; n < 30; n += 5) {
    int s = duff(b, a, n);
    for (int i = 0; i < 30; i++) s = s * 7 + b[i];
    printf("duff %d %d\n", n, s);
  }
  for (int x = -5; x < 6; x++) printf("branches %d %d %d\n", x, branches(x, 1), branches(x, 5) + branches(x, 3));
  for (int x = 0; x < 9; x++) printf("before %d %d\n", x, before(x));
  for (int n = 0; n < 12; n++) printf("around %d %d\n", around(n), ticks);
  printf("addressed %ld %ld %ld\n", addressed(1L << 40), addressed(5), addressed(6));
  return 0;
}
