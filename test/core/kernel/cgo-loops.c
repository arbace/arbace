/* Loops the raiser left to cf2g before queue 863 (doc/core/SPEC.md §14.13), a program of bin/core-kernel cgo-sample: each run
   must equal ci's. A for whose step is several statements (i++, j--) is Go's one parallel assignment when no part reads what
   one before it wrote, else its step ends the body; a do-while with a continue is Go's for over a truth value, its condition
   the step; a continue that must pass statements (a step of several, a condition with effects) finds them at the body's head,
   passed the first time. The raiser's faults do-continue (a continue ends the loop), dead-tail (a loop a break leaves taken
   for an endless one) and step-parallel (a dependent step made
   one assignment) break it (cgo-controls). */
#include <stdio.h>

/* independent: i, j = i+1, j-1 */
static int cross(const int *p, int n) {
  int i, j, s = 0;
  for (i = 0, j = n - 1; i < j; i++, j--) {
    if (p[i] == 3)
      continue;
    s = s * 7 + p[i] * p[j];
  }
  return s * 10 + i - j;
}

static int strided(int n) {
  int i, j, s = 0;
  for (i = 0, j = 100; i < n; i += 2, j -= 3)
    s = s * 3 + i * j;
  return s + i + j;
}

/* dependent: j reads the new i */
static int chained(int n) {
  int i, j, s = 0;
  for (i = 0, j = 1; i < n; i++, j = i * 3)
    s = s * 5 + j;
  return s;
}

/* a step of a call, after a break's way out */
static int calls;
static int tick(int v) { calls++; return v + 1; }
static int stepped(int n) {
  int i, k = 0;
  for (i = 0;; i = tick(i), k += 2) {
    if (i > n)
      break;
    k = k * 3 + i;
  }
  return k * 100 + calls;
}

/* a function of a value whose last statement is a loop, its condition two statements and a value (950906-1's form): a number halved to nothing */
static int ends(int n) {
  while (({ n /= 2; calls += 10; n; }))
    calls += n;
}

/* C's own statements nothing reaches: after an endless loop, after a return (left out: vet's unreachable code); those after a
   loop a break leaves stay */
static int endless(int n) {
  for (;;) {
    if (n > 50)
      return n;
    n = n * 2 + 1;
  }
  return n;
}
static int dead_break(int n) {
  for (;;) {
    if (n > 50)
      return n;
    n += 7;
    continue;
    break;
  }
  return 4;
}
static int left(int n) {
  int k = 1;
  for (;;) {
    if (n > 9)
      break;
    n++, k += n;
  }
  switch (k & 1) {
  case 0: return n * 2; break;
  default: return k; k = 0;
  }
  return 5;
}

static int beside(int n) {
  int i, k = 1, s = 0;
  for (i = 0; i < n; i = tick(i), k += i) {
    if (k & 1)
      continue;
    s += k;
  }
  return s;
}

/* continue goes to the condition */
static int odd(int n) {
  int s = 0;
  do {
    if (n & 1)
      continue;
    s = s * 3 + n;
  } while (--n > 0);
  return s;
}

static int twice_in(int n) {
  int s = 0, i = 0;
  do {
    int k = 0;
    do {
      if (++k == 2)
        continue;
      if (k > 5)
        break;
      s += k * i;
    } while (k < n);
    if (i == 1)
      continue;
    s += 100;
  } while (i++ < 3);
  return s;
}

int main(void) {
  int a[6] = {1, 2, 3, 4, 5, 6};
  printf("%d %d %d %d\n", cross(a, 6), chained(4), stepped(3), beside(6));
  printf("%d %d %d\n", odd(7), twice_in(8), strided(7));
  printf("%d %d %d %d\n", endless(3), dead_break(3), left(4), left(5));
  ends(13);
  printf("%d\n", calls);
  return 0;
}
