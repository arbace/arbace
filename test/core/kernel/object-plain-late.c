/* A scalar local declared where it gets its first value (doc/core/SPEC.md §15.48, rule 5); and where the declaration stays: read or written in
   a branch or a loop before, its address taken, its own value in the first one, a name of an inner block, a goto over it, a structure.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-late.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: plain-late */
/* c2r-mutant: plain-asm */
/* c2r-text: let total: i32 = */
/* c2r-text: let mut i: i32 = 2; */
/* c2r-text: let mut early: i32 = 0; */
/* c2r-no-text: unused */
/* c2r-text: let a: i32 = unsafe { */
/* c2r-text: let asked: *mut pair = p; */
struct pair { int a, b; };
int member(struct pair *p) { int a, b; a = p->a; b = 3; p->b = b; b = a + p->b; return a * b; }
int asks(struct pair *p) { struct pair *asked; asked = p; return !asked ? -1 : asked->a; }
static void set(int *p, int v) { *p = v; }
int plain(int n) {
  int total, i, k, unused;
  unsigned char c;
  long *none;
  n += 1;
  total = n * 2;
  c = (unsigned char)(total + 250);
  i = 2;
  while (i < n) { k = i * i; i += k > 9 ? 3 : 1; n += k & 1; }
  none = 0;
  return total + c * 1000 + i + n + (none == 0);
}
int branch(int n) {
  int early, late;
  if (n > 3) early = n; else early = -n;
  late = early * 2;
  early = 5;
  return late * 10 + early;
}
int looped(int n) {
  int last, sum = 0;
  for (int i = 0; i < n; i++) { int here; if (i) sum += last; here = i * 7; last = here + 1; }
  last = 3;
  return sum + last;
}
int address(int n) { int x, y; set(&x, n); y = x + 1; x = y * 2; return x * 100 + y; }
int inner(int n) { int x, r = 0; { int x = n; r += x; x = 9; r += x; } x = 4; return r * 10 + x; }
int own(int n) { int x = 0; x = x + n; int y; y = n; y += y; return x * 100 + y; }
int over(int n) { int r = 1; if (n > 2) goto out; int k; k = n + 1; r = k * 5; out: return r; }
int whole(int n) { struct pair p, q; p.a = n; p.b = 2; q = p; q.a += 1; return p.a * 100 + q.a * 10 + q.b; }
/* the locals an asm's operands name, in its text alone */
static __inline__ int days(int weeks) { __asm__("imull %1, %0" : "+r"(weeks) : "r"(7) : "cc"); return weeks; }
int dated(int n) { int a = days(n + 2), b; b = days(a - n); return a * 100 + b; }
