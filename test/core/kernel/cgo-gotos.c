/* CR4b's gotos (doc/core/SPEC.md §14.4; queue task 669), a program of bin/core-kernel cgo-sample: each run must equal ci's.
   C's goto and labels as Go's: a forward goto over a declaration (the function's variables hoisted), a backward one, a goto
   out of nested loops, gotos to a cleanup label, a backward goto out of a block whose uninitialized local keeps its value
   (as ci's slot does); then GNU's case ranges and statement expressions in a switch. */
#include <stdio.h>

static int forward(int k) {
  int r = 1;
  if (k > 3) goto big;
  r += k;
  int mid = r * 2;
  r = mid + 1;
big:
  r *= 10;
  return r;
}

static int backward(int n) {
  int i = 0, s = 0;
again:
  s += i * i;
  if (++i < n) goto again;
  return s;
}

static int nested(int n) {
  int found = -1;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      if (i * j == 12) { found = i * 100 + j; goto done; }
done:
  return found;
}

static int cleanup(int k) {
  int rc = 0;
  int a = k + 1;
  if (a < 0) { rc = -1; goto out; }
  int b = a * 3;
  if (b > 20) { rc = -2; goto out; }
  rc = a + b;
out:
  printf("cleanup %d %d\n", k, rc);
  return rc;
}

static int keep(int n) {
  int c = 0;
top:
  {
    int x;
    if (c == 0) x = 7;
    c++;
    if (c < n) goto top;
    return x + c;
  }
}

static int ranges(int v) {
  switch (v) {
  case 1 ... 3: return 10;
  case 4: return 20;
  case 5 ... 9: return 30 + ({ int t = v * 2; t > 12 ? t : 0; });
  default: return ({ int u = v; u - 1; });
  }
}

int main(void) {
  printf("%d %d %d %d\n", forward(2), forward(5), backward(5), nested(7));
  printf("%d %d %d\n", cleanup(1), cleanup(10), cleanup(-5));
  printf("%d %d\n", keep(3), keep(1));
  for (int v = 0; v < 11; v++) printf("%d ", ranges(v));
  printf("\n");
  return 0;
}
