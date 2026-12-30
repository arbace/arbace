/* CR4b's labels as values taken plain (doc/core/SPEC.md §14.4, CR4b-Q22; queue task 822), a program of bin/core-kernel
   cgo-sample: each run must equal ci's. The census's largest machine class over C's torture lists after Q21 was
   :computed-goto (22 functions, 15 by it alone). A label's address is ci's, crt.LabelBase plus the code ci's builder gave the
   label (read off the linked program), so a static table of them, their differences and their arithmetic are ci's; goto *e
   is a Go switch on e over the function's address-taken labels, each case a goto (opened into blocks as Q20 and Q21's), its
   default a panic. A computed goto beside a nested function stays machine (nested). The shapes: a static table and
   differences from a base (walk), a label and a distance (lamp), a static table of differences (toll), an address taken in an
   if's block (mark); the torture tests' 920501-4 and -5 (a dispatch loop) and comp-goto-2 (nested). Machine before 822 (census
   :computed-goto), plain after but nested. The raiser's fault label-code (cgo-controls: a label's code one off) breaks it. */
#include <stdio.h>

static char trail[32];

/* a static table by the signs' letters, and differences from its first label, kept in shorts */
static int walk(const char *signs, short *gap) {
  static void *const by_letter[] = {&&left, &&right, &&rest};
  int east = 0, steps = 0;
  gap[0] = &&right - &&left;
  gap[1] = &&rest - &&left;
  goto *by_letter[*signs - 'a'];
left:
  east--;
  trail[steps++] = '<';
  signs++;
  if (*signs != 'a')
    goto *(&&left + gap[*signs == 'c']);
  goto *by_letter[0];
right:
  east += 4;
  trail[steps++] = '>';
  goto *by_letter[*++signs - 'a'];
rest:
  trail[steps] = 0;
  return east;
}

/* a label in the middle and a distance to either side */
static int lamp(int level) {
  int watt = 5;
  long off = level > 1 ? &&bright - &&mid : level ? 0 : &&dim - &&mid;
  goto *(&&mid + off);
dim:
  watt -= 3;
mid:
  watt *= 2;
  if (level)
    return watt;
bright:
  watt += 40;
  return watt;
}

/* a static table of label differences */
static int taken;
static int toll(int kind) {
  static const int ways[] = {&&cart - &&foot, 0, &&coach - &&foot};
  goto *(&&foot + ways[kind]);
cart:
  taken += 6;
  goto paid;
coach:
  taken += 15;
foot:
  taken++;
paid:
  return taken;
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

/* an address taken in an if's block, kept and compared, no goto * */
static void *kept;
static int mark(int deep) {
  int seen = kept != 0;
  if (deep > 2) {
    kept = &&below;
    deep -= 2;
  below:
    seen += 10 * deep;
  }
  return seen + (kept == &&below) * 100;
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
  short gap[2];
  int code[] = {0, 1, 0, 1, 2};
  int east = walk("abbac", gap);
  printf("walk %d %s gaps %d %d\n", east, trail, gap[0], gap[1]);
  east = walk("aac", gap);
  printf("walk %d %s\n", east, trail);
  for (int i = 0; i < 3; i++) {
    printf("lamp %d ", lamp(i));
    printf("toll %d\n", toll(i));
  }
  printf("interp %d\n", interp(code, 5));
  printf("mark %d\n", mark(0));
  printf("mark %d\n", mark(5));
  printf("mark %d\n", mark(1));
  printf("nested %d %d\n", nested(2), nested(-3));
  return 0;
}
