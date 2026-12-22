/* Structs by value in natively called frames (queue 832, doc/core/BACKEND-PILOT.md §21): a C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-agg.nodes, raised into native-agg.core (arbace.kernel.cstruct/flat-text, unit name
   native-agg); its output through write(2). Aggregates of 1, 3, 8, 12, 16 (four floats, two doubles), 24, 64 and 300 bytes
   passed by value (ci's Call: Size bytes copied into the callee's C frame at its parameter's offset), mixed with integer and
   float parameters; aggregates returned (ci's hidden result address, the callee's integer slot 0, its RetM's copy); a callee
   that writes its copy (the caller's object unchanged), a chain passing a parameter on, recursion 300 deep, a result passed
   on as an argument, objects in the statics and on the stack. bin/core-kernel native-sample runs it on the evaluator, against
   native-agg.out (its output and status), and natively, against the evaluator's run. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long dbits(double d) { union { double d; unsigned long u; } x; x.d = d; return x.u; }

struct S1 { char c; };
struct S3 { char a, b, c; };
struct S8 { int a, b; };
struct S12 { int a, b, c; };
struct S16 { long a, b; };
struct F4 { float a, b, c, d; };
struct D2 { double x, y; };
struct S24 { double x, y, z; };
struct B64 { long v[8]; };
struct H300 { unsigned char b[300]; };

static long s1(struct S1 s) { return s.c * 3; }
static long s3(struct S3 s) { return s.a + 7 * s.b + 49 * s.c; }
static long s8(struct S8 s) { return s.a * 1000 + s.b; }
static long s12(int k, struct S12 s, long m) { return k * s.a + s.b * m - s.c; }
static long s16(struct S16 s, struct S8 t) { return (s.a ^ t.a) + (s.b ^ t.b); }
static double f4(struct F4 f, double w) { return f.a * w + f.b - f.c * f.d; }
static double d2(struct D2 d, struct D2 e) { return d.x * e.y - d.y * e.x; }
static double s24(struct S24 s) { return s.x + s.y * 2 + s.z * 4; }
static long b64(struct B64 b) { long h = 0; for (int i = 0; i < 8; i++) h = h * 31 + b.v[i]; return h; }
static long h300(struct H300 h) { long t = 0; for (int i = 0; i < 300; i++) t = t * 7 + h.b[i]; return t; }
/* the callee writes its copy: the caller's object stays */
static long scribble(struct S16 s) { s.a = -1; s.b = -2; return s.a + s.b; }
/* a chain: a natively called frame passes its own parameter on */
static double pass2(struct S24 s, int k) { s.z += k; return s24(s); }
static double pass1(struct S24 s, int k) { s.y -= k; return pass2(s, k + 1) + s24(s); }
/* recursion with an aggregate parameter */
static long deep(struct S12 s, int n) {
  if (n == 0) return s.a + s.b + s.c;
  s.a += n; s.b ^= n; s.c -= 1;
  return deep(s, n - 1) * 3 + n;
}
/* aggregates returned (the hidden result address) */
static struct S8 mk8(int i) { struct S8 r = { i, -i }; return r; }
static struct S16 mk16(long a, long b) { struct S16 r; r.a = a * b; r.b = a - b; return r; }
static struct S24 mk24(double x) { struct S24 r = { x, x * x, -x }; return r; }
static struct B64 mk64(int k) { struct B64 r; for (int i = 0; i < 8; i++) r.v[i] = (long)k * i - i; return r; }
static struct S24 twist(struct S24 s) { struct S24 r = { s.z, s.x, s.y }; return r; }
/* a local live across an aggregate's call: its result's temporary is not the local's place */
static long keepsret(int i) {
  struct S16 live = { i, i * 7 };
  struct S16 t = mk16(i, 2);
  return live.a * 3 + live.b + t.a - t.b;
}
static struct S12 nest(int n) { if (n == 0) { struct S12 z = { 1, 2, 3 }; return z; } struct S12 r = nest(n - 1); r.a += r.c; r.c = n; return r; }

static struct S24 gs = { 0.5, 1.5, 2.5 };
static struct B64 gb;
static struct H300 gh;

int main(void) {
  unsigned long h = 0;
  for (int i = 0; i < 20; i++) {
    struct S1 a = { (char)i };
    struct S3 b = { (char)i, (char)(i + 1), (char)(i * 3) };
    struct S8 c = { i, i * i };
    struct S12 d = { i, -i, 3 * i };
    struct S16 e = { (long)i << 40, -(long)i };
    h = h * 31 + s1(a) + s3(b) + s8(c) + s12(i, d, i + 5) + s16(e, c);
  }
  say("ints", h);
  h = 0;
  for (int i = 0; i < 20; i++) {
    struct F4 f = { i * 0.5f, 1.0f / (i + 1), (float)i, -0.25f };
    struct D2 x = { i * 1.25, 3.0 }, y = { -2.0, i * 0.5 };
    struct S24 s = { i, 1.0 / (i + 1), i * 0.125 };
    h = h * 31 + dbits(f4(f, i * 0.1)) + dbits(d2(x, y)) + dbits(s24(s));
  }
  say("floats", h);
  for (int i = 0; i < 8; i++) gb.v[i] = i * 77 - 5;
  for (int i = 0; i < 300; i++) gh.b[i] = (unsigned char)(i * 13);
  say("big", (unsigned long)(b64(gb) ^ h300(gh)));
  struct S16 keep = { 11, 22 };
  long sc = scribble(keep);
  say("keep", (unsigned long)(keep.a * 100 + keep.b + sc));
  h = 0;
  for (int k = 0; k < 10; k++) h = h * 31 + dbits(pass1(gs, k));
  say("chain", h);
  struct S12 d0 = { 5, 6, 7 };
  say("deep", (unsigned long)deep(d0, 300));
  h = 0;
  for (int i = 0; i < 20; i++) {
    struct S8 a = mk8(i);
    struct S16 b = mk16(i, 3);
    struct S24 c = mk24(i * 0.5);
    struct B64 d = mk64(i);
    h = h * 31 + s8(a) + s16(b, a) + dbits(s24(c)) + b64(d) + dbits(s24(twist(twist(c))));
  }
  say("rets", h);
  for (int i = 0; i < 10; i++) h = h * 31 + keepsret(i);
  say("live", h);
  struct S12 n = nest(40);
  say("nest", (unsigned long)(n.a * 1000 + n.b * 10 + n.c));
  return (int)(h & 0x3f) ^ 0x20;
}
