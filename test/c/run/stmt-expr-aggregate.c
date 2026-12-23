/* ci-run verdict: exit 0. Jumps out of a GNU statement expression whose value is an aggregate: return, break, continue and goto
   (forward, back, computed), each taken and not; as an initializer, an assignment's right side, a call's argument, a returned
   value, a member's base, inside another statement expression and in a compound literal and a braced list. The core's evaluator
   dropped the jump and read the address it had left unset (c-left-3-1223: stmt-expr-jumps.c's ret_m, "segmentation fault at
   0x0"). Checks itself. */
struct S { int a, b; };
struct L { long v[9]; };
struct N { struct S s; int c; };
static int sum(int x, struct S s, int y) { return x + s.a * 10 + s.b + y; }
static long last(struct L l) { return l.v[0] + l.v[8]; }

static int init(int n) { struct S s = ({ struct S t = {n, 2}; if (n < 0) return -7; t; }); return s.a + s.b; }
static int assign(int n) { struct S s = {1, 1}; s = ({ struct S t = {n, 2}; if (n < 0) return -7; t; }); return s.a + s.b; }
static struct S whole(int n) { return ({ struct S t = {n, 2}; if (n < 0) return (struct S){-7, 0}; t; }); }
static int member(int n) { return ({ struct S t = {n, 2}; if (n < 0) return -7; t; }).a + 1; }
static int arg(int n) { return sum(1, ({ struct S t = {n, 2}; if (n < 0) return -7; t; }), 3); }
static long large(int n) { return last(({ struct L t = {{n, [8] = 4}}; if (n < 0) return -7; t; })); }
static int brk(int n) {
  int r = 0;
  for (int i = 0; i < 5; i++) { struct S s = ({ struct S t = {i, 2}; if (i == n) break; t; }); r += s.a + s.b; }
  return r;
}
static int cont(int n) {
  int r = 0;
  for (int i = 0; i < 5; i++) r += sum(0, ({ struct S t = {i, 2}; if (i == n) continue; t; }), 0);
  return r;
}
static int sw(int k, int n) {
  struct S s = {0, 0};
  switch (k) { case 1: s = ({ struct S t = {n, 2}; if (n < 0) break; t; }); s.b += 100; break; default: s.a = 50; }
  return s.a + s.b;
}
static int fwd(int n) {
  struct S s = {0, 9};
  s = ({ struct S t = {n, 2}; if (n < 0) goto out; t; });
  s.b = 100;
out:
  return s.a + s.b;
}
static int back(int n) {
  int i = 0;
again:;
  struct S s = ({ struct S t = {i++, 2}; if (i < n) goto again; t; });
  return s.a * 10 + s.b;
}
static int computed(int n) {
  void *p = &&out;
  struct S s = ({ struct S t = {n, 2}; if (n < 0) goto *p; t; });
  return s.a + s.b;
out:
  return -9;
}
static int nest(int n) {
  struct S s = ({ struct S o = ({ struct S t = {n, 2}; if (n == 1) return -1; t; }); if (n == 2) return -2; o.b++; o; });
  return s.a * 10 + s.b;
}
static int literal(int n) {
  struct N v = (struct N){({ struct S t = {n, 2}; if (n < 0) return -7; t; }), 5};
  return v.s.a + v.s.b * 10 + v.c;
}
static int braced(int n) {
  struct N v = {.c = 5, .s = ({ struct S t = {n, 2}; if (n < 0) return -7; t; })};
  return v.s.a + v.s.b * 10 + v.c;
}
static int either(int n) {
  struct S z = {8, 8}, s = n ? ({ struct S t = {n, 2}; if (n < 0) return -7; t; }) : z;
  return s.a + s.b;
}
static int dropped(int n) { ({ struct S t = {n, 2}; if (n < 0) return -7; t; }); return 4; }

int main(void) {
  if (init(-1) != -7 || init(5) != 7) return 1;
  if (assign(-1) != -7 || assign(5) != 7) return 2;
  if (whole(-1).a != -7 || whole(5).a != 5 || whole(5).b != 2) return 3;
  if (member(-1) != -7 || member(5) != 6) return 4;
  if (arg(-1) != -7 || arg(5) != 56) return 5;
  if (large(-1) != -7 || large(5) != 9) return 6;
  if (brk(3) != 9 || brk(9) != 20) return 7;
  if (cont(3) != 78 || cont(9) != 110) return 8;
  if (sw(1, -1) != 0 || sw(1, 5) != 107 || sw(0, 5) != 50) return 9;
  if (fwd(-1) != 9 || fwd(5) != 105) return 10;
  if (back(4) != 32 || back(0) != 2) return 11;
  if (computed(-1) != -9 || computed(5) != 7) return 12;
  if (nest(1) != -1 || nest(2) != -2 || nest(3) != 33) return 13;
  if (literal(-1) != -7 || literal(5) != 30) return 14;
  if (braced(-1) != -7 || braced(5) != 30) return 15;
  if (either(-1) != -7 || either(5) != 7 || either(0) != 16) return 16;
  if (dropped(-1) != -7 || dropped(5) != 4) return 17;
  return 0;
}
