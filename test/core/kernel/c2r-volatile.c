/* c-volatile-1222 (doc/core/SPEC.md §12.11, §15.3): a volatile lvalue's accesses printed core::ptr::read_volatile and
   write_volatile, as many as C makes and no plain one beside them; the kernel's READ_ONCE and WRITE_ONCE are such lvalues by a
   cast. A program's are printed so as a module's (the kernel profile's) are, and run through rust-front's pack of core
   (CS-volatile-6 (b)). No run shows the difference (one thread): each function's counts are pinned (c2r_volatile_pin),
   c2r-volatile: FUNCTION READS WRITES [SPLIT], SPLIT those of a misaligned member of a packed struct, through
   c2r_rt::Unaligned (rustc's debug build stops at the plain one); the controls print every access plain
   (C2R_FAULT=volatile-plain) and every one as an aligned place's (volatile-aligned). Its status: 42. */
#define READ_ONCE(x) (*(const volatile __typeof__(x) *)&(x))
#define WRITE_ONCE(x, v) (*(volatile __typeof__(x) *)&(x) = (v))
struct S { int a; volatile int v; unsigned lo : 3, hi : 5; int r[3]; };
union U { int i; volatile unsigned char b[4]; };
static volatile int g = 1;
static volatile const int ro = 7;
static int arr[4];
static volatile int va[4];
static volatile struct S vs = { 1, 2, 3, 4, { 5, 6, 7 } };
static struct S s;
static union U u;
static volatile _Bool flag;
static int *volatile vp = arr;
struct L { struct L *volatile n; int x; };
struct P { int a; long b; };
static volatile struct P vq = { 1, 2 };
struct __attribute__((packed)) K { char c; volatile int v; int *volatile q; struct { char d; int i; } n; volatile short a[2]; volatile float f; };
static struct K k = { 1, 2, arr, { 3, 4 }, { 5, 6 }, 1.5f };
static volatile struct K kv = { 1, 2, arr, { 3, 4 }, { 5, 6 }, 2.5f };
static int one = 1;
static int *volatile qq = &one;
static int *volatile *volatile pp = &qq;
/* c2r-volatile: once 2 1 */
__attribute__((noinline)) static int once(int *p) { int a = READ_ONCE(*p); WRITE_ONCE(p[1], a + 1); return a + READ_ONCE(p[1]); }
/* c2r-volatile: whole 2 1 */
__attribute__((noinline)) static int whole(void) { int a = g; g = a + 1; return ro; }
/* c2r-volatile: updates 4 4 */
__attribute__((noinline)) static int updates(void) { g += 2; g++; int o = va[1]++; return o + ++va[2]; }
/* c2r-volatile: dropped 2 0 */
__attribute__((noinline)) static void dropped(volatile int *p) { g; (void)*p; }
/* c2r-volatile: members 3 2 */
__attribute__((noinline)) static int members(struct S *p) { p->a = 3; p->v = 4; s.v = p->v; return p->a + s.v + vs.r[1]; }
/* c2r-volatile: bits 3 1 */
__attribute__((noinline)) static int bits(void) { vs.hi = 9; return vs.hi + vs.lo; }
/* c2r-volatile: bytes 1 1 */
__attribute__((noinline)) static int bytes(void) { u.i = 0; u.b[1] = 1; return u.b[1] + (u.i >> 8); }
/* c2r-volatile: copy 1 1 */
__attribute__((noinline)) static int copy(void) { struct S t = vs; t.a = 11; vs = t; return t.r[2]; }
/* c2r-volatile: pointer 3 1 */
__attribute__((noinline)) static int pointer(void) { *vp = 5; vp++; return *vp + 1; }
/* c2r-volatile: truth 1 1 */
__attribute__((noinline)) static int truth(int x) { flag = x; return flag ? 1 : 0; }
/* c2r-volatile: chained 0 1 */
__attribute__((noinline)) static int chained(void) { int a = g = 6; return a; }
/* c2r-volatile: local 2 1 */
__attribute__((noinline)) static int local(int n) { volatile int i = n; i = i + 1; return i; }
/* c2r-volatile: bitvalue 3 2 */
__attribute__((noinline)) static int bitvalue(void) { int a = vs.lo = 13; int b = ++vs.hi; return a * 100 + b; }
/* c2r-volatile: chain 2 0 */
__attribute__((noinline)) static int chain(struct L *p) { return p->n->n->x; }
/* c2r-volatile: overflow 1 1 */
__attribute__((noinline)) static int overflow(int a) { int o = __builtin_add_overflow(a, 1, &g); return o + g; }
/* c2r-volatile: pair 1 1 */
__attribute__((noinline)) static long pair(int a) { struct P t = vq; t.b += a; vq = t; return t.a * 10 + t.b; }
/* c2r-volatile: operands 0 0 */
__attribute__((noinline)) static int operands(void) { __asm__ volatile("" : "+m"(g) : "m"(va[2])); return 1; }
/* c2r-volatile: plain 0 0 */
__attribute__((noinline)) static int plain(int *p) { int a = *p; *p = a + 1; s.a = *p; return s.a + arr[3]; }
/* c2r-volatile: split 2 2 4 */
__attribute__((noinline)) static int split(void) { k.v = 42; k.a[1] = 3; return k.v + k.a[1]; }
/* c2r-volatile: splitone 3 1 4 */
__attribute__((noinline)) static int splitone(int i) { kv.v++; return kv.v + kv.a[i]; }
/* c2r-volatile: splitptr 2 1 3 */
__attribute__((noinline)) static int splitptr(struct K *p) { p->q = &one; return *p->q + (int)(p->f * 2); }
/* c2r-volatile: splitin 1 1 2 */
__attribute__((noinline)) static int splitin(void) { kv.n.i = 9; return kv.n.i; }
/* c2r-volatile: splitlocal 2 1 2 */
__attribute__((noinline)) static int splitlocal(void) { volatile struct K t = k; t.v = 7; return t.v + t.c; }
/* c2r-volatile: splitplain 0 0 */
__attribute__((noinline)) static int splitplain(struct K *p) { p->n.i = 5; return p->n.i; }
/* c2r-volatile: nested 5 1 */
__attribute__((noinline)) static int nested(void) { pp = &qq; return **pp + *qq + (*pp == &one); }
static volatile struct S *volatile pv = &vs;
static struct S *volatile ps = &s;
/* c2r-volatile: bitptr 6 1 */
__attribute__((noinline)) static int bitptr(void) { pv->hi = 9; ps->lo = 5; int a = ps->hi = 3; return pv->hi + s.lo + a; }
int main(void) {
  int x[2] = { 1, 0 }, t = 0;
  t += once(x) == 3; t += whole() == 7 && g == 2; t += updates() == 1 && g == 5; dropped(&va[3]);
  t += members(&s) == 13; t += bits() == 12; t += bytes() == 2; t += copy() == 7 && vs.a == 11;
  t += pointer() == 1 && arr[0] == 5; t += truth(4) == 1; t += chained() == 6; t += local(3) == 4; t += plain(x) == 2;
  struct L l1 = { 0, 8 }, l2 = { &l1, 2 }, l3 = { &l2, 3 }; t += chain(&l3) == 8; t += overflow(9) == 10; t += pair(3) == 15 && vq.b == 5;
  t += bitvalue() == 510; t += operands();
  t += split() == 45; t += splitone(1) == 9 && splitone(0) == 9; t += splitptr(&k) == 4; t += splitin() == 9; t += splitlocal() == 8;
  t += splitplain(&k) == 5; t += nested() == 3; t += bitptr() == 17;
  return t == 25 ? 42 : t;
}
