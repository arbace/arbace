/* K3's c2r, anonymous members (queue 816, K3-D7 (a), doc/core/K3-BRIEF.md §5's K3-S3; C11 6.7.2.1 p13, KDS §4.1): a struct
   or union member of no name whose members are the containing record's, as the kernel's struct page, task_struct and pid have
   them. A struct in a union and a union in a struct, nested two deep, with bit-fields inside and beside; read, written,
   updated, their addresses taken, through a pointer and an arrow chain; positional initializers (braced and elided) and
   designated ones naming a member inside; copies; sizeof and offsetof. The review of 816 added lo_of and set_get (a union
   reached through an anonymous member in a function otherwise safe: an unsafe access, H1), struct gen (a member C names
   __anon_0 inside an anonymous one, M1) and union sib (two anonymous structs in a union, the later one's member read: the
   control anon-union-sibling). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stddef.h>

union word { struct { unsigned short lo; unsigned short hi; }; unsigned int all; };

struct tagged {
  int tag;
  union { int i; float f; unsigned char bytes[4]; };
  int tail;
};

struct deep {
  long id;
  union {
    struct { short a; short b; };
    struct { unsigned char c0, c1, c2, c3; };
    int whole;
  };
  struct { int x; struct { int y; int z; }; };
};

struct bits {
  int head;
  struct { unsigned f1 : 3; unsigned f2 : 5; signed f3 : 4; };
  unsigned flag : 1;
  union { unsigned short half; unsigned char low; };
};

union sib { struct { int a; int b; }; struct { int pad[2]; int c; }; };

struct gen { struct { int __anon_0; int pad; }; int z; };

struct inner { int v; };
struct outer { int n; union { struct inner *in; long bitsof; }; };

static int lo_of(unsigned v) { union word w = { .all = v }; return w.lo; }

static int set_get(int x) { union { struct { int a; }; float f; } u = { .a = x }; u.a += 1; return u.a; }

static int sum_tagged(const struct tagged *t) { return t->tag + t->i + t->tail; }

static void bump(struct deep *d) {
  d->a += 1;
  d->b -= 2;
  d->y *= 3;
  ++d->z;
  d->x++;
}

int main(void) {
  union word w;
  w.all = 0x12345678u;
  printf("word %x %x %zu\n", w.lo, w.hi, sizeof w);
  w.hi = 0xabcd;
  printf("word %x\n", w.all);

  struct tagged t = { 1, { 2 }, 3 };
  struct tagged e = { 4, 5, 6 };
  struct tagged d = { .tag = 7, .i = 8, .tail = 9 };
  printf("tagged %d %d %d %d %d %d\n", t.tag, t.i, t.tail, e.i, e.tail, d.i);
  printf("sum %d %d %zu %zu\n", sum_tagged(&t), sum_tagged(&d), offsetof(struct tagged, i), offsetof(struct tagged, tail));
  t.f = 1.5f;
  printf("bytes %d %d %d %d\n", t.bytes[0], t.bytes[1], t.bytes[2], t.bytes[3]);
  int *pi = &e.i;
  *pi = 50;
  printf("e.i %d\n", e.i);

  struct deep g = { 100, { { 1, 2 } }, { 3, { 4, 5 } } };
  struct deep h = { .id = 200, .whole = 0x01020304, .x = 6, .y = 7, .z = 8 };
  printf("deep %ld %d %d %d %d %d\n", g.id, g.a, g.b, g.x, g.y, g.z);
  printf("deep %ld %d %d %d %d %d %d %d\n", h.id, h.c0, h.c1, h.c2, h.c3, h.x, h.y, h.z);
  bump(&g);
  struct deep k = g;
  k.whole = 0;
  printf("bumped %d %d %d %d %d, copy %d %d\n", g.a, g.b, g.x, g.y, g.z, k.a, k.z);
  printf("deep %zu %zu %zu %zu\n", sizeof(struct deep), offsetof(struct deep, b), offsetof(struct deep, x), offsetof(struct deep, z));

  struct bits b = { 1, { 5, 17, -3 }, 1, { 0x1234 } };
  printf("bits %d %u %u %d %u %x %x\n", b.head, b.f1, b.f2, b.f3, b.flag, b.half, b.low);
  b.f2 = 31;
  b.f3 += 1;
  b.low = 0xff;
  struct bits *pb = &b;
  pb->f1 = pb->f1 + 1;
  printf("bits %u %u %d %x %zu\n", pb->f1, pb->f2, pb->f3, pb->half, sizeof b);

  struct inner in = { 42 };
  struct outer o = { 1, { &in } };
  struct outer *po = &o;
  po->in->v += 1;
  printf("outer %d %d\n", po->in->v, in.v);

  printf("lo_of %x set_get %d\n", lo_of(0x12345678u), set_get(4));
  union sib s;
  s.pad[0] = 1;
  s.pad[1] = 2;
  s.c = 3;
  printf("sib %d %d %d %zu %zu\n", s.a, s.b, s.c, sizeof s, offsetof(union sib, c));
  struct gen g1 = { { 1, 2 }, 3 };
  g1.__anon_0 = 5;
  struct gen g2 = { .__anon_0 = 4, .z = 1 };
  printf("gen %d %d %d %d %d %d\n", g1.__anon_0, g1.pad, g1.z, g2.__anon_0, g2.pad, g2.z);
  return 0;
}
