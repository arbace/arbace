/* objects and their parts, one small function each, as gcc 15.2 has them: initializers (designators in another order, braces left out, ranges,
   strings of every width, a union's first member and another, a flexible array, addresses), compound literals in a loop, bit-fields (signed,
   past a zero-width one), volatile structures and unions of 3 to 24 bytes, packed and at an odd address, const and volatile given by a typedef.
   Written to find a fault, none found (krev-1226). Judged against gcc's object of this file,
   linked with object-data-shapes.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
extern int tick(int);
struct in { u8 a; int b; }; struct s { int x; struct in i[3]; u8 t[5]; int y; };
int a5i(int k) { struct s v = { .y = tick(5), .x = tick(6), .i[1].b = tick(7), .i[0] = { .b = tick(8), .a = tick(9) } }; return v.y * 1000 + v.x * 100 + v.i[1].b * 10 + v.i[0].b + v.i[0].a + v.i[2].b; }
int a6i(void) { struct s v = { 1, { { 2, 3 }, 4, 5, [2].b = 6 }, "abcde", 7 }; return v.x + v.i[0].a * 2 + v.i[0].b * 3 + v.i[1].a * 5 + v.i[1].b * 7 + v.i[2].a * 100 + v.i[2].b * 11 + v.t[4] + v.y; }
static const u16 w16[] = u"a\u00e9\U0001F600"; static const u32 w32[] = U"\U0001F600z"; static const char u8s[] = "\u00e9\xff\0q"; static const u8 pre[] = u8"\U0001F600";
int a7i(int i) { return sizeof w16 * 1000000 + sizeof w32 * 10000 + sizeof u8s * 100 + sizeof pre + w16[i] + w32[i & 1] + u8s[i] + pre[i]; }
int a8i(void) { int r[6] = { [0 ... 3] = tick(10), [2] = 5, [5] = tick(11) }; return r[0] + r[1] * 10 + r[2] * 100 + r[3] * 1000 + r[4] + r[5] * 7; }
int a9i(int n) { int t = 0; for (int i = 0; i < n; i++) { struct s *p = &(struct s){ .x = i, .t = { [1] = i } }; t = t * 3 + p->x + p->t[0] + p->t[1] * 2 + p->i[0].b; p->i[0].b = 77; } return t; }
union un { u8 b[8]; int i; struct { u16 h, k; }; };
int b1i(int v) { union un u = { .i = v }; union un w = { .k = v }; union un z = { { [6] = 3 } }; return u.b[0] + u.b[1] * 2 + w.b[2] * 3 + w.b[0] + z.b[6] * 5 + z.i; }
struct bf { int a : 5; u32 b : 11; _Bool c : 1; int : 4; long d : 20; } ;
long b2i(int v) { struct bf f = { v, v, v, v }; struct bf g = { .d = v * 100000, .a = 17 }; return f.a + f.b * 10L + f.c * 100000L + f.d * 1000000L + g.a * 7 + g.d; }
struct fl { int n; int e[]; }; static struct fl fl = { 3, { 1, 2, 3 } }; static struct { struct fl *p; } hp = { &fl };
int b3i(int i) { return hp.p->e[i] + hp.p->n * 10; }
void b3w(int v) { hp.p->n = v; } /* so that fl is written: LLVM lays an object nobody writes in .rodata, gcc in .data */
_Bool c4i(int n) { _Bool b[3] = { n, 2, 0.5 }; return b[0] + b[1] + b[2] == 3; }
int c8i(void) { char s[4] = "abcd", t[] = { "xy" }, *p = (char[]){ "pq" }; p[0]++; return s[3] + sizeof t + p[0] + p[2]; }
struct s glb = { .i = { [1] = { 1, 2 }, { 3, 4 } }, .x = 9, .i[1].a = 8 }; struct s *gp = &glb; int *gq = &glb.i[1].b + 2, gd = &glb.y - &glb.x;
int c9i(void) { return glb.i[1].a + glb.i[1].b * 10 + glb.i[2].a * 100 + glb.i[2].b * 1000 + (gq == &glb.i[2].b) + gd + gp->x; }
struct z { u8 a : 3; u8 : 0; u8 b : 5; u16 c : 9; u16 : 0; u16 d : 4; u32 e : 20, f : 12; };
u64 a1v(volatile struct z *p, int v) { p->a = v; p->b = v; p->c += v; p->d = v; p->e = v * 7; p->f--; return p->a + p->b * 10ul + p->c * 1000ul + p->d * 1000000ul + p->e * 100000000ul + p->f; }
struct z a2v(int v) { struct z x = { .b = v, .d = v, .f = v }; struct z y = x; y.a = v; y.c = ~v; x.e = y.c; y.e = x.e; return y; }
struct p3 { u8 x[3]; }; struct p7 { u8 x; u16 y; u32 z; } __attribute__((packed)); struct p12 { int a; u8 b; int c; }; struct p16 { void *p; u32 k; }; struct p24 { long a; u8 *p; _Bool b; }; union pu { u8 a[5]; u16 b; };
struct p3 b1v(volatile struct p3 *p, struct p3 v) { struct p3 r = *p; *p = v; return r; }
struct p7 b2v(volatile struct p7 *p, struct p7 v) { struct p7 r = *p; *p = v; p->z += r.y; return r; }
struct p12 b3v(volatile struct p12 *p, int i) { p[i] = p[i + 1]; return p[i]; }
struct p16 b4v(volatile struct p16 *p, struct p16 *q) { *p = *q; q->k++; *q = *p; return *q; }
long b5v(volatile struct p24 *p, struct p24 v) { struct p24 w = (*p = v, *p); return w.a + *w.p + w.b; }
int b6v(volatile union pu *p, union pu v) { *p = v; return (*p).a[4] + p->b; }
typedef const int ci; typedef volatile int vi; typedef const struct p12 cp; static ci k1[3] = { 1, 2, 3 }; static cp k2 = { 4, 5, 6 }; static vi v1[2] = { 7, 8 }; typedef int arr3[3]; static const arr3 k3 = { 9, 10, 11 };
int c1v(int i) { v1[i & 1] = v1[i & 1] + 1; v1[0] += k1[i]; return k1[i] + k2.b + v1[i & 1] * 100 + k3[i] + (int)sizeof(arr3); }
