/* CR4b's labels as values taken plain (doc/core/SPEC.md §14.4, CR4b-Q22; queue task 822), a program of bin/core-kernel
   cgo-sample: each run must equal ci's. The census's largest machine class over C's torture lists after Q21 was
   :computed-goto (22 functions, 15 by it alone). A label's address is ci's, crt.LabelBase plus the code ci's builder gave the
   label (read off the linked program), so a static table of them, their differences and their arithmetic are ci's; goto *e
   is a Go switch on e over the function's address-taken labels, each case a goto (opened into blocks as Q20 and Q21's), its
   default a panic. A computed goto beside a nested function stays machine (nested). The torture tests' shapes: 920302-1
   (a static table, differences from a base), 920501-3 (&&base + n), pr70460 (a static table of differences), 990208-1 (an
   address taken in an if's block), 920501-4 and -5 (a dispatch loop), comp-goto-2 (nested). Machine before 822 (census
   :computed-goto), plain after but nested. The raiser's fault label-code (cgo-controls: a label's code one off) breaks it. */
#include <stdio.h>

static char buf[32];

/* a static table and differences from a base (920302-1) */
static void run_table(const short *ip, short *optab) {
  void *base = &&x;
  char *bp = buf;
  static void *tab[] = {&&x, &&y, &&z};
  if (ip == 0) {
    int i;
    for (i = 0; i < 3; ++i)
      optab[i] = (short)((char *)tab[i] - (char *)base);
    return;
  }
x:
  *bp++ = 'x';
  goto *((char *)base + *ip++);
y:
  *bp++ = 'y';
  goto *((char *)base + *ip++);
z:
  *bp++ = 'z';
  *bp = 0;
}

/* &&base + n (920501-3) */
static int counted(const unsigned short *ip) {
  int x = 0;
base:
  x++;
  if (x == 4)
    return x * 10 + ip[0];
  goto *((char *)&&base + *ip++);
}

/* a static table of label differences (pr70460) */
static int c;
static void diffs(int k) {
  static int b[] = {(char *)&&lab1 - (char *)&&lab0, (char *)&&lab2 - (char *)&&lab0};
  void *a = (char *)&&lab0 + b[k];
  goto *a;
lab1:
  c += 1;
lab2:
  c += 2;
lab0:
  c += 4;
}

/* a dispatch loop over a local table, a target inside a loop's body and one in an if's block */
static int interp(const int *code, int n) {
  void *ops[] = {&&op_add, &&op_dbl, &&op_end};
  int acc = 0, pc = 0;
  goto *ops[code[pc]];
  while (pc < n) {
    acc -= 1000;
  op_add:
    acc += 3;
    pc++;
    goto *ops[code[pc]];
  }
  if (acc > 1) {
  op_dbl:
    acc *= 2;
    pc++;
    goto *ops[code[pc]];
  }
op_end:
  return acc * 100 + pc;
}

/* an address kept and compared, no goto * (990208-1) */
static void *kept;
static int keep(int cond) {
  if (cond) {
  here:
    kept = &&here;
  }
  return kept != 0;
}

/* beside a nested function: stays machine (comp-goto-2) */
static int nested(int a) {
  int inner(int b) { return b + 1; }
  void *p = &&out;
  if (a > 0)
    goto *p;
  a = inner(a);
out:
  return a;
}

int main(void) {
  short optab[3], p[5];
  unsigned short z[4] = {0, 0, 0, 7};
  int code[] = {0, 1, 0, 1, 2};
  run_table(0, optab);
  p[0] = optab[1];
  p[1] = optab[0];
  p[2] = optab[1];
  p[3] = optab[2];
  run_table(p, optab);
  printf("table %s %d %d %d\n", buf, optab[0], optab[1], optab[2]);
  diffs(0);
  diffs(1);
  printf("counted %d diffs %d interp %d\n", counted(z), c, interp(code, 5));
  printf("keep %d %d nested %d %d\n", keep(0), keep(1), nested(2), nested(-3));
  return 0;
}
