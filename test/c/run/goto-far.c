/* ci-run verdict: exit 0. Jumps in one statement list of some 4,000 statements, 512 labels among them (L_a_b_c, three octal digits): forward and backward, into a nested block, a loop's body, an if's branch and a switch in it, and out of each. ci walked the list from its
   start at every jump. model() takes the same steps with no goto; exit 0 when both end alike. An argument is the number of steps (ci-label-index-1223). */
#include <stdio.h>
#include <stdlib.h>
static unsigned x, sum; static long left; static int last;
#define STEP(a, b, c) x = x * 1103515245u + 12345u + (0##a##b##c); sum = (sum << 5 | sum >> 27) ^ x; last = 0##a##b##c; \
  if (--left < 0) goto out; \
  if ((x >> 16 & 7) == 1) goto L_##c##_##a##_##b; if ((x >> 16 & 7) == 2) goto L_##b##_##a##_##c; if ((x >> 16 & 7) == 3) goto L_##c##_##b##_##a; if ((x >> 16 & 7) == 4) goto L_##b##_##c##_##a;
#define PLAIN(a, b, c) L_##a##_##b##_##c: STEP(a, b, c)
#define BLOCK(a, b, c) { sum += 3; { L_##a##_##b##_##c: STEP(a, b, c) } sum ^= 9; }
#define LOOP(a, b, c) while (x >> 20 & 1) { sum += 5; L_##a##_##b##_##c: STEP(a, b, c) sum ^= 17; }
#define BRANCH(a, b, c) if (x >> 21 & 1) { sum += 7; L_##a##_##b##_##c: STEP(a, b, c) sum ^= 33; } else sum += 11;
#define SWITCH(a, b, c) switch (x >> 22 & 3) { case 0: sum += 13; break; case 1: sum += 15; L_##a##_##b##_##c: STEP(a, b, c) sum ^= 65; /* on into default */ default: sum += 17; }
#define ROW(k, p, q) k(p, q, 0) k(p, q, 1) k(p, q, 2) k(p, q, 3) k(p, q, 4) k(p, q, 5) k(p, q, 6) k(p, q, 7)
#define PAGE(k, p) ROW(k, p, 0) ROW(k, p, 1) ROW(k, p, 2) ROW(k, p, 3) ROW(k, p, 4) ROW(k, p, 5) ROW(k, p, 6) ROW(k, p, 7)
__attribute__((noinline, optimize("O0"))) /* gcc -O2 is slow on it */
static void far(void) {
again:
  PAGE(PLAIN, 0) PAGE(BLOCK, 1) PAGE(LOOP, 2) PAGE(PLAIN, 3) PAGE(BRANCH, 4) PAGE(SWITCH, 5) PAGE(LOOP, 6) PAGE(PLAIN, 7)
  goto again;
out:;
}
enum { plain, block, loop, branch, sw };
static const int kind[8] = { plain, block, loop, plain, branch, sw, loop, plain };
static void model(void) {
  int k = 0, jumped = 0;
  for (;;) {
    int a = k >> 6, b = k >> 3 & 7, c = k & 7, how = kind[a], in = 1;
    if (!jumped) switch (how) { /* come to from the statement before it */
      case block: sum += 3; break;
      case loop: if (in = x >> 20 & 1) sum += 5; break;
      case branch: if (in = x >> 21 & 1) sum += 7; else sum += 11; break;
      case sw: switch (x >> 22 & 3) { case 0: sum += 13; in = 0; break; case 1: sum += 15; break; default: sum += 17; in = 0; } break;
    }
    jumped = 0;
    if (in) {
      x = x * 1103515245u + 12345u + k; sum = (sum << 5 | sum >> 27) ^ x; last = k;
      if (--left < 0) return;
      int t = x >> 16 & 7, to = t == 1 ? c << 6 | a << 3 | b : t == 2 ? b << 6 | a << 3 | c : t == 3 ? c << 6 | b << 3 | a : t == 4 ? b << 6 | c << 3 | a : -1;
      if (to >= 0) { k = to; jumped = 1; continue; }
      switch (how) { case block: sum ^= 9; break; case loop: sum ^= 17; continue; /* its condition again */ case branch: sum ^= 33; break; case sw: sum ^= 65; sum += 17; break; }
    }
    k = k + 1 & 511;
  }
}
int main(int argc, char **argv) {
  long n = argc > 1 ? atol(argv[1]) : 100000;
  x = 1; sum = 0; left = n; far(); unsigned x1 = x, sum1 = sum; int last1 = last;
  x = 1; sum = 0; left = n; model();
  printf("%08x %08x %03o\n%08x %08x %03o\n", x1, sum1, last1, x, sum, last);
  return !(x1 == x && sum1 == sum && last1 == last);
}
