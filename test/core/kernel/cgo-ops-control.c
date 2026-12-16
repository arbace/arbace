/* CR4b's operation coverage, control and aggregates (doc/core/SPEC.md §11.3, §14; queue task 669), a program of bin/core-kernel
   cgo-sample: its run must equal ci's. && and || of two, three and four operands and ?: and GNU's ?: with side effects in
   their later operands (each operand a call that prints, so a lost or reordered operand shows); the comma operator; for,
   while and do-while loops with statements in their conditions, break and continue in nested loops; switches with
   fallthrough, a default in the middle and a default first; struct values copied, passed and returned between plain
   functions; a union of one word; VLAs; block-scope and file-scope statics as Go variables; a call through a function
   pointer; an address-taken local (the C frame); initializer lists; sizeof; a void expression returned from a void function
   (gcc's extension, CR4a's §11.7 Q9 (b): a call, a comma, a conditional, a cast to void), and a comma as a statement. */
#include <stdio.h>

static int trace;

static int t(int v) {
  trace = (trace * 10 + (v & 7)) % 100003;
  printf("t%d ", v);
  return v;
}

static int pair(int x, int y) { return x * 10 + y; }

static void logic(int a, int b) {
  int r;
  r = t(a) && t(b); printf("| and2 %d\n", r);
  r = t(a) && t(b) && t(a + b); printf("| and3 %d\n", r);
  r = t(a) && t(1) && t(b) && t(2); printf("| and4 %d\n", r);
  r = t(a) || t(b); printf("| or2 %d\n", r);
  r = t(a) || t(b) || t(3); printf("| or3 %d\n", r);
  r = t(a) || t(0) || t(b) || t(4); printf("| or4 %d\n", r);
  r = (t(a) && t(b)) || (t(5) && !t(b)); printf("| mixed %d\n", r);
  r = t(a) ? t(b) : t(6); printf("| cond %d\n", r);
  r = t(a) ? (t(b) ? t(1) : t(2)) : t(b) ? t(3) : t(4); printf("| nested %d\n", r);
  r = t(a) ?: t(7); printf("| elvis %d\n", r);
  r = (t(a), t(b), t(a + b)); printf("| comma %d\n", r);
  if (t(a) && t(b)) printf("| if-and\n"); else printf("| else-and\n");
  if (t(a) || t(b) || t(0)) printf("| if-or\n");
  while (t(a) && trace < 0) printf("never\n");
  printf("| args %d %d %d\n", t(1), t(2), t(a + 3));   /* ci evaluates the arguments right to left */
  printf("| pair %d\n", pair(t(4), t(b + 5)));
  printf("| trace %d\n", trace);
}

static int pos;
static const char text[] = "ab,cd;;e";

static int next(void) { return text[pos] ? text[pos++] : 0; }

static int loops(int n) {
  int c, words = 0, sum = 0, i, j;
  pos = 0;
  while ((c = next()) != 0) {        /* an assignment in the condition */
    if (c == ',' || c == ';') { words++; continue; }
    sum += c;
  }
  printf("loops while %d %d\n", words, sum);
  for (i = 0; (j = i * i) < n; i++) sum += j;  /* a statement in a for's condition */
  printf("loops for-cond %d %d %d\n", i, j, sum);
  for (int k = 0, m = n; k < m; k += 2) {
    if (k == 4) continue;
    for (j = 0; ; j++) {
      if (j > k) break;
      if ((j & 1) == 0) continue;
      sum += k * j;
    }
    if (sum > 1000) break;
  }
  printf("loops nested %d\n", sum);
  i = n;
  do {
    sum -= i;
  } while (--i > 0 && t(i) != 3);
  printf("| loops do %d %d\n", sum, i);
  i = 0;
  do i += 3; while (i < 0);
  for (;;) {
    if (++i > 10) break;
  }
  j = 0;
  while (j < n) j++;
  printf("loops tail %d %d\n", i, j);
  return sum;
}

static int sw(int x, long y, char c) {
  int a = 0;
  switch (x) {
  case 1: a += 1;
  case 2: a += 2; break;
  default: a += 100;
  case 3: a += 3;
  case 4: a += 4; break;
  case -5: return -5;
  }
  switch (y) {
  case 10000000000L: a *= 2; break;
  case 0: a--;
  }
  switch (c) {
  default: a += 7; break;
  case 'a': a += 'a';
  case 'b': a += 1000;
  }
  switch ((unsigned)x) {
  case 4000000000u: a = -a; break;
  }
  printf("sw %d %ld %d: %d\n", x, y, c, a);
  return a;
}

struct pt { int x, y; };
struct shape { struct pt a, b; long id; unsigned char tag[3]; double w; };

static struct pt pt_add(struct pt p, struct pt q) { struct pt r = { p.x + q.x, p.y + q.y }; return r; }

static struct shape grow(struct shape s, int k) {
  struct shape c = s;            /* a struct copy */
  c.a = pt_add(c.a, s.b);
  c.b.x *= k; c.b.y -= k;
  c.id = s.id * 1000 + k;
  c.tag[k % 3] = (unsigned char)(c.tag[0] + 200);
  c.w = s.w / k;
  return c;
}

static void show(struct shape s) {
  printf("shape %d %d %d %d %ld %d %d %d %a\n", s.a.x, s.a.y, s.b.x, s.b.y, s.id, s.tag[0], s.tag[1], s.tag[2], s.w);
}

union word { unsigned u; float f; int i; };

static unsigned word_bits(float f) {
  union word w;
  w.f = f;
  unsigned u = w.u;
  w.i = -1;
  printf("union %08x %d %u\n", u, w.i, w.u);
  return u;
}

/* a union value assigned (in the C frame) */
static int union_copy(float f) {
  union word w, w2;
  w.f = f;
  w2 = w;
  w2.u ^= 0xff;
  printf("union_copy %08x %d\n", w2.u, w2.i);
  return w2.i;
}

/* a union initialized from a union value: a copy of its word */
static int union_init(union word w) {
  union word w3 = w;
  printf("union_init %d\n", w3.i);
  return w3.i;
}

/* a union value passed to a function */
static int union_pass(int k) {
  union word w;
  w.i = k;
  return union_init(w) + 1;
}

static long vla(int n) {
  int m = n + 1;
  int v[n];
  long w[m];
  for (int i = 0; i < n; i++) v[i] = i * i - 3;
  for (int i = 0; i <= n; i++) w[i] = i ? w[i - 1] * 2 + v[i - 1] : 1;
  printf("vla %d %ld\n", v[n - 1], w[n]);
  return w[n];
}

/* a VLA sized by an expression (int64 arithmetic over signed names), and its sizeof (its length times its element size) */
static int vla_expr(int n) {
  short v[n * 2];
  for (int i = 0; i < n * 2; i++) v[i] = (short)(i * 1000);
  printf("vla_expr %d %d\n", v[n * 2 - 1], (int)sizeof v);
  return v[n];
}

static int hits;              /* a file-scope static, a Go variable */
static long table[4] = { 3, 1, 4, 1 };

static int stat(int k) {
  static int calls;           /* a block-scope static */
  static long last = -1;
  calls++;
  hits += k;
  table[k & 3] += calls;
  long prev = last;
  last = k;
  printf("stat %d %d %ld %ld %ld\n", calls, hits, prev, table[0], table[k & 3]);
  return calls;
}

static int nots(signed char c, unsigned char uc, short s, unsigned short us) {
  struct local { char a; short b; } l = { c, s };   /* a tag declared in a function */
  int r = !c + 2 * !uc + 4 * !s + 8 * !us + 16 * !l.a + 32 * !l.b;
  printf("nots %d\n", r);
  return r;
}

static int sq(int x) { return x * x; }
static int neg(int x) { return -x; }

static int indirect(int k) {
  int (*fp)(int) = k & 1 ? sq : neg;
  int (*fs[2])(int) = { sq, neg };
  int r = fp(k) + fs[0](k + 1) + fs[1](3);
  printf("indirect %d\n", r);
  return r;
}

static int frame(int k) {
  int x = k, arr[4] = { 1, 2, 3, 4 };
  int *p = &x;                /* address-taken: the C frame */
  int *q = arr + 1;
  *p += 5; q[1] *= x; *q = -*q;
  printf("frame %d %d %d %d %d\n", x, arr[0], arr[1], arr[2], arr[3]);
  return x + arr[2];
}

static int vn;
static void vsink(int x) { vn += x; printf("vsink %d\n", x); }
static void vother(int x) { vn -= x; printf("vother %d\n", x); }
static void v_call(int x) { return vsink(x); }
static void v_comma(int x) { return x++, vsink(x); }
static void v_comma3(int x) { return vsink(x), x *= 3, vother(x); }
static void v_cond(int c, int x) { return c ? vsink(x) : vother(x); }
static void v_cast(int x) { return (void)(vn += x); }

int main(void) {
  logic(1, 2); logic(0, 3); logic(2, 0);
  printf("loops %d %d\n", loops(7), loops(30));
  int s = 0;
  for (int x = -5; x <= 6; x++) s += sw(x, x == 2 ? 10000000000L : x == 3 ? 0 : x, (char)(x < 0 ? 'a' : 'b' + x));
  s += sw((int)4000000000u, 1, 'z');
  printf("sw sum %d\n", s);
  struct shape a = { { 1, 2 }, { 3, -4 }, 77, { 9, 8, 7 }, 2.5 };
  struct shape b = grow(a, 2), c = grow(b, 3);
  show(a); show(b); show(c);
  struct pt p = pt_add(a.a, c.b);
  printf("pt %d %d\n", p.x, p.y);
  printf("word %u %u %d\n", word_bits(1.0f), word_bits(-0.1f), union_copy(2.5f));
  printf("union_init %d\n", union_pass(77));
  printf("vla %ld %ld %d\n", vla(1), vla(9), vla_expr(20));
  for (int k = 0; k < 4; k++) stat(k * 3);
  printf("hits %d\n", hits);
  printf("indirect %d %d\n", indirect(3), indirect(4));
  printf("frame %d\n", frame(6));
  printf("nots %d %d\n", nots(0, 1, 0, 2), nots(-1, 0, 3, 0));
  v_call(1); v_comma(1); v_comma3(2); v_cond(1, 5); v_cond(0, 7); v_cast(4);
  int ca = 0; ca++, vsink(ca), ca += 10;
  printf("void %d %d\n", vn, ca);
  printf("sizeof %d %d %d\n", (int)sizeof(struct shape), (int)sizeof a.tag, (int)sizeof(union word));
  return 0;
}
