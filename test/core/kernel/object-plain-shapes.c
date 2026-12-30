/* The dead shapes C's macros leave (doc/core/SPEC.md §15.48, rule 3): do { } while (0), constant conditions, an if alone in an else; and
   where they stay: a loop a goto continues, a do { } while (0) something breaks or continues, an operand with an effect beside a constant.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-shapes.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: plain-do0 */
/* c2r-mutant: plain-and */
/* c2r-no-text: : loop { */
/* c2r-no-text: wrapping_add(200) */
/* c2r-no-text: && true */
/* c2r-text: } else if n == 2 { */
/* c2r-text: } != 0 && false */
#define DEBUG 0
#define CHECKS 1
#define ONCE(x) do { x; } while (0)
#define LOG(x) do { if (DEBUG) steps += (x); } while (0)
#define PAIR(a, b) do { int t_ = (a); ONCE(steps += t_); steps += (b); } while (0)
int steps;
static int calls;
static int next(void) { return ++calls; }
int once(int n) {
  int r = n;
  ONCE(r += 2);
  LOG(1000);
  PAIR(n, r);
  do { if (n == 3) break; r *= 2; if (n == 4) continue; r += 1; } while (0);
  return r;
}
int consts(int n) {
  int r = 0;
  if (CHECKS && n > 1) r += 1;
  if (DEBUG || n > 2) r += 2;
  if (DEBUG && next()) r += 4;
  if (next() && DEBUG) r += 8;
  if (next() || CHECKS) r += 16;
  if (!DEBUG) { int k = n * 3; r += k; } else r += 100;
  if (DEBUG) r += 200; else if (n == 5) r += 300; else r += 400;
  while (DEBUG) r++;
  return r * 100 + calls;
}
int typed(int n) { long w = CHECKS ? 1 : 2L; return (int)(w << 40 >> 38) + (DEBUG ? n : 7) * 3 + (int)sizeof(CHECKS ? 'a' : n); }
int chain(int n) {
  if (n == 1) return 10;
  else { if (n == 2) return 20; else { ONCE(steps++); if (n == 3) return 30; } }
  return 40;
}
int again(int n) {
  int r = 0;
retry:
  r += n--;
  if (n > 0) goto retry;
  return r;
}
int nested(int n) {
  int r = 0;
  for (int i = 0; i < n; i++) do { if (i == 2) continue; if (i == 4) break; r += i; do { r += 10; if (r > 60) break; r += 1; } while (0); } while (0);
  return r;
}
