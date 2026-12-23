/* The names c2r makes for itself in a function's body against C's own (doc/core/SPEC.md §15.24): GNU C's labels `x$` and `$1`.
   `x$` and c2r_u_x_24_ were one Rust label, a break reaching the inner block (110 for 100, rustc warning only of a label shadowed);
   `$1` was a flattened statement's own state too, two arms of one `match` (it looped for ever). Then what the dispatch tier
   hoists: a second `match` was `r#match_1`, the identifier of C's match_1 (686 for 1844), a second `x` the function x_1; its state
   against a file-scope `st`, and main's parameters against a file-scope `_argc`. A vector helper's `a` and `i` against two objects.
   Controls part-prefix, own-label, own-suffix. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>

static int st = 40, _argc = 2, a = 3, i = 4;
static int x_1(int k) { return k * 2; }
typedef int v4 __attribute__((vector_size(16)));

static int part(int k) {
  int r = 0;
  if (k == 2) goto c2r_u_x_24_;
  if (k == 1) goto x$;
  if (k == 3) goto c2r_u_x_24_;
  r += 1;
x$: r += 10;
c2r_u_x_24_: r += 100;
  return r;
}

static int letters(int k) {
  int r = 0;
  if (k == 2) goto c2r_u_caf_e9_;
  if (k == 1) goto café;
  if (k == 3) goto c2r_u_caf_e9_;
  r += 1;
café: r += 10;
c2r_u_caf_e9_: r += 100;
  return r;
}

static int own(int n) {
  int r = 0, i = 0;
  if (n % 2) goto $1;
  if (n % 3 == 0) goto $2;
  for (i = 0; i < 2; i++) {
    r += 10;
    if (n == 4) { $2: r += 100; }
    if (i) { $3: r += 3; } else { $0: r += 5; }
  }
  goto $4;
$1: r += 1;
  if (n == 3) goto $3;
  if (n == 5) goto $0;
$4: return r + 1000;
}

static int state(int n) {
  int x = n, r = 0;
  switch (n) {
    case 0: do { int x = 7; r += x + st;
    case 1: r += x_1(n); st++; } while (r < 60);
    case 2: { int x = 9; r += x; }
  }
  int (*f)(int) = x_1;
  return r + x + f(1) + (f == x_1) + st;
}

static int raw(int n) {
  int match_1 = 300, match = 2, r = 0;
top:
  if (n > 1) goto end;
  { int match = 20; match++; match_1 *= 2; r += match; n++; }
  if (n < 2) goto top;
  if (n == 5) goto end;
end:
  r += match_1 + match;
  if (n == 2) { n = 9; goto top; }
  return r;
}

int main(void) {
  for (int k = 0; k < 4; k++) printf("%d %d ", part(k), letters(k));
  puts("");
  for (int n = 0; n < 7; n++) printf("%d ", own(n));
  puts("");
  for (int n = 0; n < 3; n++) printf("%d ", state(n));
  printf("%d %d %d %d\n", st, _argc, raw(1), raw(0));
  v4 v = {a, i, 1, 2}, w = v + v;
  printf("%d %d\n", w[0], w[1]);
  return 0;
}
