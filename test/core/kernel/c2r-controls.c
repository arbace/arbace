/* K2's controls' fixture (bin/core-kernel c2r-controls; bin/lib/core/c2r's c2r_faults; doc/core/SPEC.md §15.11): printed
   unfaulted it passes every judge of §15.5 (twice the same, the round trip, the layout lines, rust-front's route, its run
   ci's); each fault arbace.kernel.c2r's C2R_FAULT plants breaks one line of it, refused by the judge it names: a plain + the
   overflow checks catch (wrap), a pointer moved by bytes (ptr), p++ as ++p (post), a struct copied by reference (copy), a
   static mut's writes dropped (static), a call's arguments unbound, in Rust's order (order), do { } while (0) looping (loop), a
   layout line's offset one off (the layout judge), a goto of the dispatch tier landing at the wrong state (dispatch). A
   variadic call's argument C promotes passed with no cast (va-promote): rust-front's front refuses it, rustc's E0617 (G15). A
   computed goto through a static table of label addresses, each address the next state's (dispatch-addr: cgoto). alloca's
   blocks (777's controls): a 1 MiB block, which musl's malloc maps and its free unmaps, read in the return's value
   (alloca-release-first: read after the release), and 2000 calls of a 32-byte block, each block's address noted
   (alloca-leak: released, musl's malloc hands out 138 addresses again and again, ci's frame one; never released, 2000). */
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

struct pair { int a; long b; };

static int hits;
static int log_[4], logn;

static int note(int v) { log_[logn++] = v; return v; }
static int sub2(int x, int y) { return x - y; }
static int disp(int n) {
  int r = 1;
  if (n > 0) goto in;
  r = 100;
  {
    int k;
  in:
    k = n * 2;
    r += k;
    if (r > 50) goto out;
  }
  r += 1000;
out:
  return r;
}
static int cgoto(int n) {
  static void *tab[] = {&&a, &&b, &&c};
  int r = 0;
  goto *tab[n % 3];
a:
  r += 1;
b:
  r += 10;
c:
  r += 100;
  return r;
}
static int vsum(int n, ...) { va_list ap; int s = 0; va_start(ap, n); while (n-- > 0) s += va_arg(ap, int); va_end(ap); return s; }

static int a_read(int k) {
  char *b = __builtin_alloca(1 << 20);
  b[(1 << 20) - 1] = (char) k;
  return b[(1 << 20) - 1] + 1;
}

static uintptr_t a_seen[2000];
static int a_n;

static void a_note(uintptr_t a) {
  for (int j = 0; j < a_n; j++) if (a_seen[j] == a) return;
  a_seen[a_n++] = a;
}

static int a_small(int k) {
  char *b = __builtin_alloca(32);
  b[0] = (char) k;
  a_note((uintptr_t) b);
  return b[0];
}

static long a_many(void) {
  long s = 0;
  for (int i = 0; i < 2000; i++) s += a_small(i & 63);
  return s * 10 + (a_n < 1000);
}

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
  printf("dispatch %d %d\n", disp(argc + 2), disp(0));
  printf("va %d\n", vsum(2, (short) argc, (char) 3));
  printf("cgoto %d %d %d\n", cgoto(argc - 1), cgoto(argc), cgoto(argc + 1));
  printf("alloca %d %ld\n", a_read(5), a_many());
  return argv[0] == 0;
}
