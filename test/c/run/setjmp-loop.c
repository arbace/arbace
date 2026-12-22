/* ci-run verdict: exit 0. setjmp in a loop, its result stored by a declaration's initializer (queue 778, review 775's
   M6): ci's builder made a setjmp statement only of an expression statement or a controlling expression, so the call in
   `int r = setjmp(jb);` belonged to no statement, setjmp recorded the function's entry, and a longjmp ran the whole body
   again from its start: the loop's counter set back to its first value, the program never ended. C11 7.13.2.1: after the
   longjmp the objects keep the values they had (a volatile one, or one not changed since setjmp), and setjmp returns
   longjmp's value. The cases: a volatile counter declared in the for's first clause, one declared before the loop, a
   while loop, nested loops, setjmp in a for's controlling expression (its first clause run once), setjmp in a do-while's
   (review 780's M2: entered again, ci's do loop ran its body before the rest of the condition), and a non-volatile
   local changed between setjmp and longjmp (its value indeterminate: only the run's end is checked). Checks itself: each
   case's turns against the values worked out from the standard; a difference returns 1 (on a back end that runs the
   body again, the run never ends: the check's timeout). Its output:
     setjmp-loop: 27 jumps, as the standard says */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf jb;
static int jumps, bad;

static void jump(int v) { jumps++; longjmp(jb, v); }

static void want(const char *what, long got, long exp) {
  if (got != exp) { bad++; printf("%s: %ld, want %ld\n", what, got, exp); }
}

static int in_for(void) {
  long seen = 0;
  for (volatile int i = 0; i < 5; i++) {
    int r = setjmp(jb);
    if (r == 0) jump(i + 1);
    want("in_for r", r, i + 1);
    seen = seen * 10 + r;
  }
  want("in_for turns", seen, 12345);
  return 0;
}

static int before_for(void) {
  volatile int i;
  long seen = 0;
  for (i = 0; i < 4; i++) {
    int r = setjmp(jb);
    if (r == 0) jump(10 + i);
    seen = seen * 100 + r;
  }
  want("before_for turns", seen, 10111213);
  want("before_for i", i, 4);
  return 0;
}

static int in_while(void) {
  volatile int i = 0;
  int sum = 0;
  while (i < 3) {
    int r = setjmp(jb), twice = r * 2;
    if (r == 0) jump(i + 7);
    sum += twice;
    i++;
  }
  want("in_while sum", sum, 2 * (7 + 8 + 9));
  return 0;
}

static int nested(void) {
  volatile int turns = 0;
  for (volatile int i = 0; i < 3; i++)
    for (volatile int j = 0; j < 3; j++) {
      int r = setjmp(jb);
      if (r == 0) jump(i * 3 + j + 1);
      want("nested r", r, i * 3 + j + 1);
      turns++;
    }
  want("nested turns", turns, 9);
  return 0;
}

static int in_condition(void) {
  volatile int t, c = 0;
  for (t = 5; setjmp(jb) < 3; t++) {
    c++;
    if (c > 10) break;
    jump(c);
  }
  want("in_condition t", t, 5);
  want("in_condition c", c, 3);
  return 0;
}

static int do_while(void) {
  volatile int k = 0, c = 0;
  do { k++; if (k == 2) jump(7); } while (setjmp(jb) < 5);
  want("do_while k", k, 2);
  k = 0;
  /* continue goes to the condition; the longjmp at k 4 resumes there, setjmp 1, and the loop goes on to the break */
  do { k++; if (k % 2) continue; c++; if (k == 4) jump(1); if (k > 9) break; } while (setjmp(jb) < 3);
  want("do_while continue k", k, 10);
  want("do_while continue c", c, 5);
  return 0;
}

static int nonvolatile(void) {
  int n = 0;
  volatile int done = 0;
  int r = setjmp(jb);
  n++;
  if (!done) { done = 1; n += 40; jump(2); }
  want("nonvolatile r", r, 2);
  return n;
}

int main(void) {
  in_for();
  before_for();
  in_while();
  nested();
  in_condition();
  do_while();
  nonvolatile();
  want("jumps", jumps, 5 + 4 + 3 + 9 + 3 + 2 + 1);
  printf("setjmp-loop: %d jumps, %s\n", jumps, bad ? "differs" : "as the standard says");
  return bad != 0;
}
