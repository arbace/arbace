/* Calls through pointers whose candidates the emitter leaves out (the review of queue 862, F1, doc/core/BACKEND-PILOT.md
   §22.2 (e)): native.ae's max-site-code bounds a call's code by an estimate, max-tcands its candidates. big8: sixty-four
   functions of eight 4,096-byte structures (the first is over the bound: none taken; without the bound arm64's encoder
   refuses big8 whole, its branches over a megabyte); big1: eight of one (three taken); kilo: twenty of one of 1,024 bytes
   (thirteen taken); many: seventy of three longs (sixty-four taken). The calls have as many arguments as no other's
   candidates. A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-cut.nodes, raised into native-cut.core
   (arbace.kernel.cstruct/flat-text, unit name native-cut); its output through write(2). bin/core-kernel native-sample runs
   it natively against the evaluator and native-cut.out, and reads what each call leaves out from both reports. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
struct s { unsigned char b[4096]; };
struct k { unsigned char b[1024]; };
#define E8(M, d) M(d##0) M(d##1) M(d##2) M(d##3) M(d##4) M(d##5) M(d##6) M(d##7)
#define E64(M) E8(M, 0) E8(M, 01) E8(M, 02) E8(M, 03) E8(M, 04) E8(M, 05) E8(M, 06) E8(M, 07)
#define E20(M) E8(M, 0) E8(M, 01) M(020) M(021) M(022) M(023)
#define E70(M) E64(M) M(0100) M(0101) M(0102) M(0103) M(0104) M(0105)
#define B8(n) static long p##n(struct s a, struct s b, struct s c, struct s d, struct s e, struct s f, struct s g, struct s h) { \
    return a.b[n] + h.b[4095 - n] * (n + 3); }
#define B1(n) static long q##n(struct s a, long x) { return a.b[n] + a.b[4095 - n] * x; }
#define K1(n) static long r##n(struct k a, long x, long y, long z) { return a.b[1023 - n] * x + y - z; }
#define L3(n) static long t##n(long x, long y, long z) { return x * (n + 3) + y - z; }
E64(B8) E8(B1, 0) E20(K1) E70(L3)
#define P(n) p##n,
#define Q(n) q##n,
#define R(n) r##n,
#define T(n) t##n,
typedef long f8(struct s, struct s, struct s, struct s, struct s, struct s, struct s, struct s);
typedef long f1(struct s, long);
typedef long fk(struct k, long, long, long);
typedef long fl(long, long, long);
static f8 *const ps[] = { E64(P) };
static f1 *const qs[] = { E8(Q, 0) };
static fk *const rs[] = { E20(R) };
static fl *const ts[] = { E70(T) };
static struct s g[8];
static struct k gk;
static long big8(f8 *f) { return f(g[0], g[1], g[2], g[3], g[4], g[5], g[6], g[7]); }
static long big1(f1 *f, long x) { return f(g[x & 7], x); }
static long kilo(fk *f, long x) { return f(gk, x, x * 3, x * 5); }
static long many(fl *f, long x) { return f(x, x * 3, x * 5); }
int main(int argc, char **argv) {
  unsigned long h = 0;
  for (int i = 0; i < 8 * 4096; i++) g[i >> 12].b[i & 4095] = i * 7 + (i >> 8);
  for (int i = 0; i < 1024; i++) gk.b[i] = i * 11 + (i >> 8);
  for (int i = 0; i < 64; i++) h = h * 31 + big8(ps[i]);
  say("big8", h);
  for (int i = 0; i < 24; i++) h = h * 31 + big1(qs[i & 7], i);
  say("big1", h);
  for (int i = 0; i < 40; i++) h = h * 31 + kilo(rs[i % 20], i);
  say("kilo", h);
  for (int i = 0; i < 210; i++) h = h * 31 + many(ts[i % 70], i);
  say("many", h);
  return (int)(h & 0x3f);
}
