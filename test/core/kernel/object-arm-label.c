/* A label at the head of an `if`'s arm inside a statement expression, and jumps to it from outside the arm (doc/core/SPEC.md §15.75): from the other
   arm, from before the `if`, from a loop and a switch within, through one such arm to the next, by an asm goto. The arm runs when its
   condition says so and when a jump does, and in no other case. Arbace's own, EPL-1.0. */
/* c2r-mutant: label-into */
/* c2r-mutant: init-jump */
extern int tick(int k);
/* the other arm's jump, or the condition's own way */
int from_arm(const int *p, int most) {
  return 10 * ({ int r = 1; if (p) { if (*p > most) goto refuse; r = tick(*p); } else { refuse: r = tick(-1); r -= 4; } r; });
}
/* the arm nobody's condition takes */
int from_before(int a) { int v = ({ int r = a; if (a & 1) goto odd; r += tick(1); if (0) { odd: r = -r; } r + 100; }); return v * 2; }
/* first arm entered, an else beside it */
int first_arm(int a) { return ({ int r = 0; if (a == 9) goto nine; if (a > 20) { nine: r += 7; } else { r += 1; tick(r); } r * 3; }); }
/* out of a loop and a switch, with an object of the arm's own */
int from_deep(const int *v, int n) {
  int s = 0;
  int bad = ({ int why = 0;
    if (n > 0) {
      for (int i = 0; i < n; i++) switch (v[i]) { case 0: goto stop; case 1: continue; case 5: if (i) goto stop; default: s += v[i]; }
      s += 1000;
    } else { stop:; int at = tick(s); why = at + 1; }
    why; });
  return s * 10 + bad;
}
/* one arm's label jumps to the next one's */
int in_steps(int a) { return ({ int r = 0; do { if (a > 3) goto near; r = a; if (0) { near: tick(5); goto far; } } while (0); if (0) { far: r = -14; } r; }) ? a : 77; }
/* the jump stands in a declaration's initializer, a statement expression of its own */
int from_init(int a, int *p) {
  if (({ int r = 0; { int *q = ({ int *t = p + 1; if (tick(a) > 2) goto shut; t; }); a += *q; } if (0) { shut: r = 1; } r; })) return -a;
  return a;
}
/* by an asm goto, the shape a read that may fail has */
int by_asm(int a) {
  return ({ int r = 3; if (a) { __asm__ goto("testl $4, %0\n\tjnz %l[fault]" : : "r"(a) : "cc" : fault); r = a; } else { fault: r = -a - 1; } r; });
}
/* two of one name's shape in one function */
int twice(int a, int b) {
  int x = ({ int r; if (a) { if (a < 0) goto none1; r = a; } else { none1: r = 50; } r; });
  int y = ({ int r; if (b) { if (b < 0) goto none2; r = b; } else { none2: r = 60; } r; });
  return x * 100 + y;
}
