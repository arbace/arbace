/* ci-run verdict: exit 0. __label__ declares a label of its block (gcc's extension): one name in two blocks, in a block inside
   another and beside the function's own, in a statement expression and its nested use, in a computed goto's table, in asm goto,
   and as the target of a nested function's goto, two sibling blocks' nested functions of one name each their own. Before
   c-left-3-1223: "duplicate label", and the second block's call ran the other block's function. Checks itself. */
#define MAX5(a) ({ __label__ out; int r = (a); if (r < 5) goto out; r = -r; out: r; })

static int nest(int n) {
  int hits = 0;
  { __label__ x; void f(int k) { hits++; if (k) f(k - 1); goto x; } f(n); hits += 1000; x: hits += 10; }
  { __label__ x; void f(int k) { hits += 2; if (k) f(k - 1); goto x; } f(n + 1); hits += 1000; x: hits += 100; }
  return hits;
}

static int named(void) {
  int r;
  { int g(void) { return 1; } r = g(); }
  { int g(void) { return 20; } r += g(); { int g(void) { return 300; } r += g(); } r += g(); }
  return r;
}

static int addr(int n) {
  int r = 0;
  { __label__ x, y; void *t[] = {&&x, &&y}; goto *t[n]; x: r += 1; y: r += 2; }
  { __label__ x, y; void *t[] = {&&x, &&y}; goto *t[n]; x: r += 10; y: r += 20; }
  return r;
}

static int level(int n) {
  int r = 0;
  { __label__ x; if (n) goto x; r += 1; { __label__ x; if (n > 1) goto x; r += 2; x: r += 4; } x: r += 8; }
  if (n == 1) { n = 0; goto x; }
  r += 16;
x:
  return r + 32;
}

/* one block's, and the function's own of the same name */
static int own(int n) {
  int r = 0;
  { __label__ z; if (n) goto z; r += 1; z: r += 2; }
  if (n > 1) goto z;
  r += 4;
z:
  return r;
}

static int asmgoto(void) {
  int r = 0;
  { __label__ x; asm goto ("" : : : : x); r += 1; x: r += 2; }
  { __label__ x; asm goto ("" : : : : x); r += 4; x: r += 8; }
  return r;
}

int main(void) {
  int i = 0, j = 1;
  { __label__ x; x: if (i++ < 1) goto x; }
  { __label__ x; x: if (j++ < 4) goto x; }
  if (i != 2 || j != 5) return 1;
  if (MAX5(3) != 3 || MAX5(7) != -7 || MAX5(MAX5(9)) != -9) return 2;
  if (nest(0) != 1 + 10 + 4 + 100 || nest(3) != 4 + 10 + 10 + 100) return 3;
  if (named() != 1 + 20 + 300 + 20) return 4;
  if (addr(0) != 33 || addr(1) != 22) return 5;
  if (level(0) != 63 || level(1) != 40 || level(2) != 56) return 6;
  if (own(0) != 7 || own(1) != 6 || own(2) != 2) return 7;
  return asmgoto() != 15 ? 8 : 0;
}
