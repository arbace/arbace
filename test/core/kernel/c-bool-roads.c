/* c2r-run: equal
   Every road a value takes into a _Bool gives value != 0, never the value's low byte or bit (core-diff-1223, SPEC §50): a line a
   road, each value one whose low byte is 0 or 2. Faults bool-low (cgo: an initializer's leaf), bool-atomic (c2r: an
   __atomic_* form's object). */
#include <stdio.h>
#include <stdarg.h>
struct s { int k; _Bool m; _Bool b : 1; _Bool a[3]; };
union u { _Bool b; int i; };
struct n { struct s s; union u u; _Bool z; };
typedef __int128 wide;
static struct s g = {1, 256, 6, {256, 2, 0}};
static _Bool gs = 512, ga[3] = {2, 256}, gf = 0.25;
static union u gu = {256};
static struct n gn = {{1, 2, 2, {256}}, {.b = 2}, 256};

static int show(struct s x) { return x.m * 10000 + x.b * 1000 + x.a[0] * 100 + x.a[1] * 10 + x.a[2]; }
static int arg(_Bool b) { return b; }
static _Bool ret(int n) { return n; }
static _Bool retw(wide n) { return n; }
static int va(int n, ...) { va_list ap; va_start(ap, n); _Bool b = va_arg(ap, int), c = va_arg(ap, double); va_end(ap); return b * 10 + c; }

static void assign(int n) {
  _Bool l, a[2]; struct s x = {0}, *p = &x; union u u; _Bool *q = &a[1];
  l = n; a[0] = n; *q = n; x.m = n; p->b = n; p->a[2] = n; u.b = n; gs = 0; gs = n;
  printf("assign %d%d%d %d %d%d %d\n", l, a[0], a[1], show(x), u.b, gs, (l = n) + (x.b = n));
}
static void init(int n, double d, int *p, wide w) {
  _Bool l = n, a[4] = {n, d, p, w}; static _Bool st = 256;
  struct s x = {.m = n, .b = n, .a = {n, d, p}}; union u u = {n};
  struct n y = {{0, n, n, {w, n}}, {n}, d};
  printf("init %d%d %d%d%d%d %d %d %d %d%d\n", l, st, a[0], a[1], a[2], a[3], show(x), u.b, show(y.s), y.u.b, y.z);
  printf("literal %d %d %d\n", show((struct s){.m = n, .b = n, .a = {n, w}}), (_Bool){n}, ((_Bool[2]){n, d})[1]);
}
static void casts(int n, float f, double d, long double e, int *p, wide w, _Complex double c, unsigned char u) {
  printf("cast %d%d%d%d%d%d%d%d\n", (_Bool)n, (_Bool)f, (_Bool)d, (_Bool)e, (_Bool)p, (_Bool)w, (_Bool)c, (_Bool)u);
  _Bool a = f, b = e, x = c, y = w, z = p, v = u;
  printf("implicit %d%d%d%d%d%d\n", a, b, x, y, z, v);
}
static void update(int n) {
  _Bool l = 1, m = 1, o = 0, i = 1, j = 1, k = 0, s = 1; struct s x = {0, 1, 1, {1, 1}}, *p = &x;
  l *= n; m += 255; o |= n; i++; ++j; k--; s <<= 1; x.m += 1; x.b++; p->a[0] += n; p->a[1] -= 2; gs = 1; gs += 511;
  printf("update %d%d%d%d%d%d%d %d %d\n", l, m, o, i, j, k, s, show(x), gs);
}
static int swap(_Bool *p, int n) { _Bool v = n, o = 0; __atomic_exchange(p, &v, &o, 0); return o * 10 + *p; }
static int cas(_Bool *p, int n) { _Bool e = 1; int r = __atomic_compare_exchange_n(p, &e, n, 0, 0, 0); return r * 100 + e * 10 + *p; }
static int generic(_Bool *p, int n) {
  _Bool v = n, o = 0, e = 0; __atomic_store(p, &v, 0); __atomic_load(p, &o, 0);
  int r = __atomic_compare_exchange(p, &e, &v, 0, 0, 0);
  return o * 100 + r * 10 + e;
}
static void atomics(int n) {
  static _Bool b; _Bool r;
  __atomic_store_n(&b, n, 0); r = b;
  printf("atomic %d%d", r, __atomic_exchange_n(&b, n * 2, 0));
  printf("%d %d %d", b, cas(&b, n), swap(&b, n)); printf(" %d %d\n", generic(&b, n), generic(&b, 0));
}

int main(void) {
  printf("static %d %d %d%d%d%d %d%d%d %d\n", show(g), show(gn.s), gn.u.b, gn.z, gs, gf, ga[0], ga[1], ga[2], gu.b);
  assign(256); assign(2); assign(0);
  init(256, 0.5, &g.k, (wide)1 << 64); init(2, 0.0, 0, 0);
  printf("call %d%d%d%d%d %d\n", arg(256), arg(2), ret(256), ret(2), retw((wide)1 << 70), va(2, 256, 0.5));
  printf("select %d %d\n", arg(g.k ? 256 : 0), ret((g.k, 512)));
  casts(256, 0.5f, 1e-300, 0.25L, &g.k, (wide)1 << 100, 0.5i, 2); casts(0, -0.0f, 0, 0, 0, 0, 0, 0);
  update(2); update(256); atomics(256); atomics(2);
  return 0;
}
