/* CR4b's frames and aggregates (doc/core/SPEC.md §14; queue task 669), a program of bin/core-kernel cgo-sample: each run
   must equal ci's. leaf's local and addr_param's parameter are in their C frames (their addresses taken) and printed with
   %p: their addresses are ci's only when every plain function between them and main lowers the C stack as ci.Enter does
   (CR4b-Q11), and vla_frames as ci's VlaAlloc does for its VLA. The rest are Go values: struct values made, copied, passed
   and returned between plain functions, bit-fields masked on store, a struct static as a Go variable, a struct and its
   result crossing ci's frame (shift is variadic, so machine), a struct in the C frame (its address taken), VLAs as Go
   slices, a union as one word (a member written over another's bytes). */
#include <stdio.h>

struct pt { int x; unsigned flag : 3; int neg : 4; double w; };
struct box { struct pt a, b; short tag[3]; };
union bits { double d; unsigned long long u; float f; };

static struct pt gp = { 1, 2, -3, 0.5 };

static long leaf(int k) {
  int local = k;
  printf("leaf %p\n", (void *)&local);
  return local;
}

static int addr_param(int v) {
  int *p = &v;
  *p += 1;
  printf("param %p\n", (void *)p);
  return v;
}

static long middle(int k) {
  long s = 0;
  for (int i = 0; i < 2; i++) s += leaf(k + i);
  return s + addr_param(k);
}

static struct pt make(int x, int f) { struct pt p = { x, f, -f, x / 4.0 }; return p; }

static struct pt bump(struct pt p) { p.x += 1; p.flag += 5; p.neg -= 9; return p; }

static double sum(struct box b) {
  double s = b.a.w;
  s += b.a.x;
  s += b.b.x;
  s += b.tag[0] * b.tag[2];
  return s;
}

static struct pt shift(struct pt p, int n, ...) { p.x += n; p.flag = n; return p; }

static int frame_struct(int x) {
  struct pt p = make(x, 1);
  struct pt *q = &p;
  q->flag = 6;
  q->neg = -2;
  int r = p.flag;
  r += q->x;
  r += p.neg;
  return r;
}

static int vla(int n) {
  int a[n];
  for (int i = 0; i < n; i++) a[i] = i * i;
  int s = 0;
  for (int i = 0; i < n; i++) s += a[i];
  return s;
}

static long vla_frames(int n) {
  int a[n];
  for (int i = 0; i < n; i++) a[i] = i;
  return leaf(a[n - 1]);
}

static unsigned long long dbits(double d) { union bits b; b.d = d; return b.u; }

static double mixed(void) { union bits b; b.u = 0x4000000000000000ull; b.f = 1.5f; return b.d; }

int main(void) {
  printf("%ld\n", middle(3));
  struct pt p = bump(make(7, 3));
  printf("%d %u %d %g\n", p.x, p.flag, p.neg, p.w);
  struct box b = { make(1, 1), p, { 4, 5, 6 } };
  printf("%g\n", sum(b));
  struct pt q = shift(p, 10);
  printf("%d %u %d %g\n", q.x, q.flag, q.neg, q.w);
  printf("%d %ld\n", vla(5), vla_frames(7));
  printf("%llx %g\n", dbits(2.0), mixed());
  gp = bump(gp);
  printf("%d %u %d %g\n", gp.x, gp.flag, gp.neg, gp.w);
  printf("%d\n", frame_struct(4));
  struct pt arr[2] = { { 1, 1, 1, 1.0 }, { 2, 2, 2, 2.0 } };
  arr[1] = arr[0];
  arr[0].x = 9;
  printf("%d %d %u\n", arr[0].x, arr[1].x, arr[1].flag);
  return 0;
}
