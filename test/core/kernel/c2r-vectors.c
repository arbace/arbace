/* K2's c2r, GNU vector types (arbace.kernel.c2r; doc/core/SPEC.md §15.3; ci's builder's CS320 (a)): a vector a
   #[repr(C, align(N))] struct of its lanes' array, N its size; its operators lane by lane in the lanes' type as ci's builder
   computes them (+ - * wrapping, / and % through c2r_rt's on the promoted lanes, shifts on the promoted lanes, & | ^ ~ and
   unary -), a scalar operand broadcast to every lane, a comparison's lanes 0 or -1 in the signed integer of the lane's size;
   a lane read and written as a place (v[i], v[i] += 1, through a pointer); a cast between vectors or to a scalar of the same
   size its bits; initializers with the elided lanes zero; vectors in a struct, a union and a static, passed and returned;
   __builtin_shuffle, __builtin_shufflevector, SSE2's cmp*pd and movmskp[ds]. Arbace's own,
   EPL-1.0. */
#include <stdio.h>

typedef signed char v16qi __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef unsigned v4su __attribute__((vector_size(16)));
typedef long v2di __attribute__((vector_size(16)));
typedef unsigned char v8qu __attribute__((vector_size(8)));
typedef int v2si __attribute__((vector_size(8)));
typedef unsigned v2su __attribute__((vector_size(8)));
typedef double v2df __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef float v2sf __attribute__((vector_size(8)));

struct S { char c; v4si v; };
union U { v2si v; int i[2]; long l; };

static v4si g = { 1, -2, 3 };
static v2df dz = { 0.5 };
static v4si gm;

static int note(int x) { printf("note %d\n", x); return x; }

static v4si twice(v4si a) { return a + a; }
static void bump(v4si *p, int k) { (*p)[k] += 10; *p = *p * 2; }

static void p4(const char *s, v4si v) { printf("%s %d %d %d %d\n", s, v[0], v[1], v[2], v[3]); }
static void pu(const char *s, v4su v) { printf("%s %u %u %u %u\n", s, v[0], v[1], v[2], v[3]); }

int main(void) {
  v4si a = { 7, -9, 2147483647, -2147483647 - 1 };
  v4si b = { 2, 4, 1, 3 };
  p4("add", a + b); p4("sub", a - b); p4("mul", a * b); p4("div", a / b); p4("rem", a % b);
  p4("and", a & b); p4("or", a | b); p4("xor", a ^ b); p4("shl", a << b); p4("shr", a >> b);
  p4("not", ~a); p4("neg", -a); p4("pos", +b);
  p4("bcast", a + 1); p4("bcast2", 100 - b); p4("shlk", b << 3); p4("mulk", note(3) * b);
  p4("lt", a < b); p4("le", a <= 2); p4("gt", a > b); p4("ge", a >= b); p4("eq", b == 4); p4("ne", a != b);

  v4su ua = { 7, 0xfffffff7u, 0x80000000u, 1 }, ub = { 2, 4, 1, 3 };
  pu("uadd", ua + ub); pu("udiv", ua / ub); pu("urem", ua % ub); pu("ushr", ua >> ub);
  p4("ult", ua < ub);

  v16qi c = { -128, 127, 100, -100, 5 }, d = { -1, 1, 100, 3, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
  v16qi e = c * d, f = c / d, h = c + d, sh = c >> 1;
  printf("char %d %d %d %d %d %d %d %d %d %d\n", e[0], e[1], e[2], f[0], f[3], h[1], h[2], sh[0], (c < d)[0], (c >= d)[2]);
  v8hi s = { 300, -300, 32767 }, t = s * 3;
  printf("short %d %d %d %d\n", t[0], t[1], t[2], (s == 300)[0]);
  v8qu q = { 200, 100, 255 };
  q = q + 100;
  printf("uchar %d %d %d %d\n", q[0], q[1], q[2], q[3]);

  v2df x = { 1.5, -2.25 }, y = { 0.5, 4.0 };
  v2df z = x * y + x / y - 1.0;
  printf("double %g %g %g %g\n", z[0], z[1], (-x)[1], (x - y)[0]);
  v2di dl = x < y;
  printf("dcmp %ld %ld\n", dl[0], dl[1]);
  v4sf fs = { 1.0f, 2.5f, -3.0f, 0.25f };
  fs = fs * 2.0f;
  printf("float %g %g %g %g\n", fs[0], fs[1], fs[2], fs[3]);

  /* lanes as places */
  v4si w = { 0 };
  w[1] = 5; w[2] += 7; w[3]--; ++w[0];
  int k = 2;
  w[k] *= 3;
  p4("lanes", w);
  bump(&w, 1);
  p4("bump", w);
  v4si *pw = &w;
  (*pw)[3] = 99;
  printf("ptr %d %d\n", (*pw)[3], pw[0][0]);
  p4("twice", twice(w));

  /* the bits: vector to vector, vector to scalar, scalar to vector */
  v2si two = { 1, -1 };
  v2su utwo = (v2su) two;
  long bits = (long) two;
  v2si back = (v2si) 0x0000000500000006L;
  v2sf fl = (v2sf) two;
  printf("bits %u %u %lx %d %d %d\n", utwo[0], utwo[1], bits, back[0], back[1], fl[0] == 1.4e-45f);
  v4si fb = (v4si) x;
  printf("fbits %x %x\n", fb[0], fb[1]);

  /* aggregates and statics */
  struct S st = { 'a', { 1, 2 } };
  st.v[3] = 4;
  st.v = st.v + g;
  printf("struct %c %d %d %d %d %d\n", st.c, st.v[0], st.v[1], st.v[2], st.v[3], (int) sizeof st);
  union U un;
  un.v = two * 3;
  printf("union %d %d %lx\n", un.i[0], un.i[1], un.l);
  gm = g * 2;
  gm[3] = 8;
  p4("static", gm);
  printf("dz %g %g\n", dz[0], dz[1]);
  printf("sizes %d %d %d %d\n", (int) sizeof (v16qi), (int) _Alignof (v4si), (int) sizeof (v2si), (int) _Alignof (v2sf));

  /* the builtins */
  v4si m = { 3, 0, 5, -2 };
  p4("shuf1", __builtin_shuffle(a, m));
  p4("shuf2", __builtin_shuffle(a, b, m));
  p4("shufv", __builtin_shufflevector(a, b, 7, 0, 5, 2));
  v2df four = { 4.0, 4.0 }, r2 = { 3.0, 5.0 };
  v2df le = (v2df) __builtin_ia32_cmplepd(r2, four);
  int mask = __builtin_ia32_movmskpd(le);
  int mlt = __builtin_ia32_movmskpd(__builtin_ia32_cmpltpd(four, r2));
  int meq = __builtin_ia32_movmskpd(__builtin_ia32_cmpeqpd(four, four));
  printf("sse %d %d %d\n", mask, mlt, meq);
  return 0;
}
