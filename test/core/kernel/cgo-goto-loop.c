/* CR4b's goto into a loop's body (doc/core/SPEC.md §14.4, CR4b-Q21; queue task 822), a program of bin/core-kernel cgo-sample:
   each run must equal ci's. After CR4b-Q20 (an if's or a plain block opened, cgo-goto-block.c) the census's goto class was
   left with loops' bodies (12 functions, 11 by it alone). The raiser opens a loop between a goto's label and the innermost
   statement list enclosing both into that list (cgo.ae's flatten-into-blocks): `for (init; c; step) S` as init,
   `top: if !c { goto brk }`, S (its own breaks `goto brk`, its continues `goto cont`), `cont: step`, `goto top`, `brk:`; a
   while's the same, a do-while's its `for {}`'s. A loop whose init declares its variable stays machine (declares; Go's for
   would own it). The shapes: into a loop of a false condition (own); the torture tests' pr77766 (into nested loops),
   vla-dealloc-1, pr38051. Machine before 822 (census :goto-into-block), plain after but declares. The raiser's fault
   open-loop (cgo-controls: an opened loop's breaks kept) breaks it. */
#include <stdio.h>

/* into a loop of a false condition, by two labels that share its body */
static int stove(int from, int door) {
  if (door)
    goto half;
  goto whole;
  for (; 0;) {
  whole:
    from += 20;
  half:
    from *= 3;
    if (from < 100)
      continue;
    from--;
  }
  return from;
}

/* into a while's body, mid-iteration */
static int into_while(int n) {
  int s = 0;
  goto mid;
  while (n > 0) {
    s += 1;
  mid:
    s += 10;
    n--;
  }
  return s * 100 + n;
}

/* into a for's body: its step, a continue and a break of its own, an inner loop's and a switch's beside them */
static int into_for(int n) {
  int i = 2, j, s = 0;
  if (n > 3)
    goto inside;
  for (i = 0; i < n * 3; i++) {
    if (i == 1)
      continue;
  inside:
    for (j = 0; j < 4; j++) {
      if (j == 2)
        break;
      s += 1;
    }
    switch (i & 3) {
    case 0:
      s += 100;
      break;
    case 1:
      continue;
    default:
      s += 1000;
    }
    if (i > 7)
      break;
    s += 10;
  }
  return s * 100 + i;
}

/* into a do-while's body, then into nested loops from outside both (pr77766) */
static int into_do(int k) {
  int s = 0, a, b;
  goto again;
  do {
    s += 3;
  again:
    s += 1;
  } while (--k > 0);
  a = 0;
  b = 0;
  if (s > 100)
    goto deep;
  for (a = 0; a < 2; a++) {
    b = 0;
    while (b < 3) {
    deep:
      s += 7;
      b++;
    }
  }
  return s * 10 + a + b;
}

/* a loop declaring its variable: stays machine */
static int declares(int n) {
  int s = 0;
  if (n > 1)
    goto in;
  s = 5;
  for (int k = 0; k < 1; k++) {
  in:
    s += 2;
  }
  return s;
}

int main(void) {
  printf("stove %d %d %d into_while %d %d\n", stove(4, 0), stove(4, 1), stove(50, 1), into_while(3), into_while(1));
  printf("into_for %d %d into_do %d %d\n", into_for(2), into_for(5), into_do(3), into_do(1));
  printf("declares %d\n", declares(1));
  return 0;
}
