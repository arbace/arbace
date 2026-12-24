/* Item 481's last commit (main's re-check, finding 5, LOW, older): a bit-field's accessors (c2r.ae's bit-accessors) named
   their parameters and locals b, v, c and w, and a file-scope object of such a name beside a bit-field printed Rust that rustc
   refuses (E0530: a binding cannot shadow a static), which rust-front accepts and runs. Now c2r_b, c2r_v, c2r_c and c2r_w,
   names no C program's can be (rust-name renames c2r_ to c2r_c_), and a binding of an accessor's that names a static refused
   by name (c2r.ae's static-shadow). Control acc-names (the old names: refused, the pin fails). Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>

static _Bool b;
static int v = 3;
static char c = 'c';
static long w = 7;
static struct { unsigned lo : 3, mid : 9; int hi : 5; } s;

int main(void) {
  b = 1;
  s.lo = 5; s.mid = 300; s.hi = -4;
  s.mid += v;
  s.hi -= (int) w;
  printf("%d %d %c %ld %u %u %d\n", b, v, c, w, s.lo, s.mid, s.hi);
  return 0;
}
