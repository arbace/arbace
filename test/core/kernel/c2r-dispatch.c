/* K2's c2r, the dispatch tier D (arbace.kernel.c2r; doc/core/SPEC.md §15.2, §15.3): a function whose control no labelled
   block or loop holds printed as `let mut st: u32 = 0; 'd: loop { match st { .. } }`. A goto into a block, a local declared
   there and one whose address escapes kept across the states (20040704-1, pr43269, pr77766); Duff's device (a case inside
   the switch's do-while); a computed goto through label addresses in a static array, and one kept in a local and compared
   (20040302-1); a goto and a return out of a statement expression in a D function, and out of one alone (printed
   structured), not taken at run time; labels whose regions cross. Arbace's own, EPL-1.0. */
#include <stdio.h>

static void bump(int *p) { *p += 3; }

/* a goto into a loop's body: its locals live across the jump, one of them addressed; a goto and a return out of a statement
   expression (never taken at run time: ci's run, the judge's reference, drops a jump out of a statement expression) */
static int into(int n) {
  int r = 0;
  if (n > 2) goto inside;
  while (r < 100) {
    int k = r + 1, acc;
    r += k;
  inside:
    k = r * 2 + n;
    acc = n;
    bump(&acc);
    r += k % 7 + acc;
    r += ({ if (r > 900) goto out; if (n < -50) return -1; 1; });
    if (n-- <= 0) break;
  }
out:
  return r;
}

/* Duff's device: the cases inside the switch's do-while */
static void duff(char *to, const char *from, int count) {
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
}

/* a computed goto: the labels' addresses in a static table, one kept in a local and compared */
static int interp(const int *code) {
  static const void *ops[] = { &&op_add, &&op_dbl, &&op_end };
  void *last = &&op_end;
  int acc = 0, pc = 0;
  goto *ops[code[pc]];
op_add:
  acc += code[pc + 1];
  pc += 2;
  goto *ops[code[pc]];
op_dbl:
  acc *= 2;
  pc += 1;
  goto *ops[code[pc]];
op_end:
  return last == ops[2] && last != ops[0] ? acc : -1;
}

/* jumps out of a statement expression alone: a goto, a continue, a return, printed structured (Rust's block expressions);
   never taken at run time, as into's */
static int sx(int n) {
  int t = 0;
  for (int i = 0; i < n; i++)
    t += ({ int v = i * 3; if (v > 20) goto done; if (v == 9) continue; v; });
  return t;
done:
  return -t;
}

static int sxr(int n) { return 1 + ({ if (n < 0) return -100; n * 2; }); }

/* crossing regions: the goto to b enters the loop a's backward goto makes */
static int cross(int n) {
  int s = n;
  if (n & 1) goto b;
a:
  s += 1;
b:
  s += 10;
  if (s < 40) goto a;
  return s;
}

int main(void) {
  char src[20], dst[21];
  int code[] = { 0, 5, 1, 0, 3, 1, 2 }, i, c;
  for (i = 0; i < 20; i++) src[i] = (char) ('a' + i);
  for (i = 0; i < 6; i++) printf("into %d %d\n", i, into(i));
  for (c = 1; c <= 20; c += 3) {
    for (i = 0; i < 21; i++) dst[i] = '.';
    duff(dst, src, c);
    dst[20] = 0;
    printf("duff %d %s\n", c, dst);
  }
  printf("interp %d\n", interp(code));
  printf("sx %d %d\n", sx(2), sx(3));
  printf("sxr %d %d\n", sxr(4), sxr(0));
  printf("cross %d %d\n", cross(2), cross(3));
  return 0;
}
