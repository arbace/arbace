/* K2's controls' fixture (bin/core-kernel c2r-controls; bin/lib/core/c2r's c2r_faults; doc/core/SPEC.md §15.11): printed
   unfaulted it passes every judge of §15.5 (twice the same, the round trip, the layout lines, rust-front's route, its run
   ci's); each fault arbace.kernel.c2r's C2R_FAULT plants breaks one line of it, refused by the judge it names: a plain + the
   overflow checks catch (wrap), a pointer moved by bytes (ptr), p++ as ++p (post), a struct copied by reference (copy), a
   static mut's writes dropped (static), a call's arguments unbound, in Rust's order (order), do { } while (0) looping (loop), a
   layout line's offset one off (the layout judge). */
#include <limits.h>
#include <stdio.h>

struct pair { int a; long b; };

static int hits;
static int log_[4], logn;

static int note(int v) { log_[logn++] = v; return v; }
static int sub2(int x, int y) { return x - y; }

int main(int argc, char **argv) {
  int big = INT_MAX - 2 + argc, w, x, n = 0, d;
  int a[4] = {10, 20, 30, 40}, *p = a, *q = a;
  struct pair s = {1, 2}, t;

  w = big + 5;
  printf("wrap %d\n", w);
  p = p + 2;
  printf("ptr %d\n", *p);
  x = *q++;
  printf("post %d %d\n", x, *q);
  t = s;
  t.a = 9;
  printf("copy %d %d\n", s.a, t.a);
  hits = 3;
  hits = hits + 4;
  printf("static %d\n", hits);
  d = sub2(note(1), note(2));
  printf("order %d %d %d\n", d, log_[0], log_[1]);
  do { n++; if (n > 3) break; } while (0);
  printf("loop %d\n", n);
  printf("pair %d %ld\n", (int) sizeof(struct pair), t.b);
  return argv[0] == 0;
}
