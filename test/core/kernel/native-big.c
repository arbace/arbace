/* Aggregates over 256 bytes (queue 862, CR12-P42 (d), doc/core/BACKEND-PILOT.md §22): by value, returned through the hidden
   address, variadic, assigned and zeroed, of 260 to 1024 bytes inline, of 1031 and 4104 bytes over the limit: ci's step. A C
   program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-big.nodes, raised into native-big.core
   (arbace.kernel.cstruct/flat-text, unit name native-big); its output through write(2). bin/core-kernel native-sample runs
   it natively against the evaluator and native-big.out; argv[1] K: also the 300 bytes at last + K (0: whole; 3797, the
   first K whose bytes cross the slab's page end: status 139). */
long __syscall3(long, long, long, long);
static void say(char tag, unsigned long v) {
  char b[48]; int k = 0;
  b[k++] = tag;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) { int d = (v >> i) & 15; b[k++] = d < 10 ? '0' + d : 'a' + d - 10; }
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
#define T(N) \
  struct s##N { unsigned char b[N]; }; \
  static struct s##N mk##N(unsigned long s) { struct s##N r; for (int i = 0; i < N; i++) { r.b[i] = s >> 33; s = s * 6364136223846793005ul + 1442695040888963407ul; } return r; } \
  static unsigned long sum##N(const unsigned char *p) { unsigned long h = 0; for (int i = 0; i < N; i++) h = h * 31 + p[i]; return h; } \
  static unsigned long by##N(int a, struct s##N x, long c, struct s##N y) { x.b[N - 1] ^= a; return sum##N(x.b) * 31 ^ sum##N(y.b) ^ c; } \
  static struct s##N swap##N(struct s##N x, int d) { if (d) return swap##N(x, d - 1); struct s##N y = x; y.b[0] = x.b[N - 1]; y.b[N - 1] = x.b[0]; return y; } \
  static unsigned long va##N(int n, ...) { __builtin_va_list ap; __builtin_va_start(ap, n); unsigned long h = 0; \
    for (int i = 0; i < n; i++) { struct s##N x = __builtin_va_arg(ap, struct s##N); h = h * 31 + sum##N(x.b) + __builtin_va_arg(ap, long); } __builtin_va_end(ap); return h; } \
  static unsigned long run##N(long s) { struct { long g; struct s##N x; long e; } f = { s, {{0}}, ~s }; unsigned long h = sum##N(f.x.b); \
    struct s##N a = mk##N(s), b = swap##N(a, s & 3); f.x = b; h = h * 31 + sum##N(f.x.b); h = h * 31 + by##N(s, a, s, f.x); \
    h = h * 31 + va##N(2, a, s, b, s + 1); struct s##N *p = &a; *p = a; h = h * 31 + sum##N(a.b); \
    return h ^ (f.g == s && f.e == ~s ? 0 : 0xbad); }
T(260) T(300) T(511) T(528) T(1024) T(1031) T(4104)
/* the unit's only read-only static (no string literal): its 300 bytes begin the slab, which ends on a page (queue 781,
   a15ff8646; item 475, main's ruling: a machine maps its read-only segment in pages), so 300 bytes at last + K end past it,
   ci's fault, for K over 3796 (the page's zeros before) */
static const struct s300 last = {{1, 2, 3, [299] = 4}};
static unsigned long at(long k) { struct s300 x = *(const struct s300 *)((const char *)&last + k); return sum300(x.b); }
int main(int argc, char **argv) {
  unsigned long h = 0;
  for (long i = 1; i < 9; i++) { h = h * 31 + run260(i); h = h * 31 + run300(i); h = h * 31 + run511(i); h = h * 31 + run528(i); h = h * 31 + run1031(i); }
  say('s', h);
  h = h * 31 + run1024(3); say('p', h);
  h = h * 31 + run4104(5); say('o', h);
  if (argc > 1) { long k = 0; for (const char *p = argv[1]; *p; p++) k = k * 10 + (*p - '0'); say('a', at(k)); }
  return (int)(h & 0x3f);
}
