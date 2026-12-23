/* ci-run verdict: exit 0. GNU's aligned (and vector_size) where no name stands: on a type name, whose whole type it aligns, a
   pointer's and an array's too, of several the last, a lower one than its type's; on a nameless bit-field, which it moves and
   what follows it, the structure's alignment left; and on a bit-field an alignment lower than its type's. The numbers are gcc
   15.2's. An enumeration's: gcc ignores aligned straight after its `}`, and takes it before the type, after a qualifier there or after
   the declarator (ci took it everywhere); of a list of declarators too. C23's `[[gnu::aligned(8)]]` there, and after any specifiers, aligns
   the type, so a pointer's target and no pointer; `[[gnu::packed]]` nothing; one of either spelling before a `struct` alone nothing. A union's own (dropped). `packed` after an `aligned` there
   gcc drops (ci packed). A type name that begins with an attribute (a read error, but in a cast). Before c-silent-2-1223 ci read the attributes and dropped the first two, and rounded the last up to the type's.
   Checks itself. */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define A(n) __attribute__((aligned(n)))
#define P __attribute__((packed))
typedef int T A(32);
typedef int A8 A(8); typedef int A16 A(16); typedef short S8 A(8);
typedef enum { e1 } A(8) E1; typedef A(8) enum { e2 } E2; typedef enum { e3 } E3 A(8); typedef enum { e4 } const A(8) E4;
union U1 { char a; } A(8); union A(16) U2 { int a; char b:1; }; typedef union { char a A(2); } A(4) U3;
typedef enum { p1 } P Q1; typedef enum { p2 } __attribute__((aligned(8), packed)) Q2; typedef enum { p3 } P A(8) Q3; typedef enum A(8) { p4 } P Q4;
struct S5 { char c; enum { p5 } A(8) P e; char d; };
typedef enum { g1 } A(8) L1, L2, L3 A(16); enum { g2 } A(8) k1 = g2, k2 = g2, *k3; struct S6 { char c; enum { g3 } A(8) m, n A(8); int k; }; struct S7 { char c; enum { g4 } A(8) m:3, n:4; char e; };
typedef enum { h1 } [[gnu::aligned(8)]] M1, M2; enum { h2 } [[gnu::aligned(8)]] j1; struct S8 { char c; enum { h3 } [[gnu::aligned(8)]] m; char e; }; struct S9 { char c; enum { h4 } [[gnu::aligned(8)]] m:3; char e; };
typedef int [[gnu::aligned(16)]] *N1, N2, N3 A(2); typedef enum { k4 } [[gnu::aligned(4)]] *N4; typedef enum { k5 } [[gnu::aligned(4)]] N5 A(1); enum N6 { k6 } [[gnu::packed]]; int [[gnu::aligned(16)]] fn1(void);
struct T1 { char c; enum { k7 } [[gnu::aligned(16)]] *m; }; struct T2 { char c; enum { k8 = -1 } [[gnu::aligned(4)]] m:1, n:8; char d; }; struct T3 { char c; int [[gnu::aligned(1)]] m; }; struct T4 { char c; int [[gnu::packed]] m; };
struct T5 { char c; int [[gnu::aligned(8)]] m A(2); }; A(16) struct T6 { char a; }; [[gnu::packed]] struct T7 { char a; int b; }; enum { k9 } [[gnu::aligned(16)]] j2, *j3; int q1 A(1), q2; extern int q3 A(1); extern int q3; extern int q4 A(2); extern int q4 A(1); [[gnu::aligned(1)]] int *q5; int [[gnu::aligned(16)]] q6 A(2); int q3 = 0, q4 = 0; extern int q7 A(2); extern int q7 A(1);
typedef enum { h5 } [[gnu::packed]] M3; typedef enum { h6 } P [[gnu::aligned(8)]] M4;
enum E5 { e5 } A(8); enum { e6 } A(8) v6; enum { e7 } v7 A(8); static enum { e8 } A(2) v8;

static int bad;
static void want(const char *w, long got, long exp) {
  if (got != exp) printf("%s: %ld, not %ld\n", w, got, exp), bad = 1;
}
#define AL(t, n) want("_Alignof(" #t ")", _Alignof(t), n)
#define ST(m, size, align, at) do { struct s m; \
    want(#m " size", sizeof(struct s), size), want(#m " align", _Alignof(struct s), align), want(#m " d", offsetof(struct s, d), at); } while (0)

int main(void) {
  AL(int A(16), 16);
  AL(int *A(16), 16);
  AL(int A(16) *, 16);
  AL(int A(16)[2], 16);
  AL(int A(2), 2);
  AL(int A(1), 1);
  AL(const int A(16) A(8), 8);
  AL(int A(8) A(16), 16);
  AL(T, 32);
  AL(T A(8), 8);
  AL(__typeof__(int A(16)), 16);
  want("sizeof(int A(16))", sizeof(int A(16)), 4);
  want("sizeof(int vector_size(16))", sizeof(int __attribute__((vector_size(16)))), 16);
  struct { char c; __typeof__(int A(16)) x; } in;
  want("a member of the type", offsetof(__typeof__(in), x), 16);
  __typeof__(int A(64)) v = 1;
  char gap = 2;
  __typeof__(int A(64)) w = 3;
  want("objects of the type", ((long)&v & 63) + ((long)&w & 63) + v + gap + w, 6);
  want("a literal of the type", (long)&(int A(64)){3} & 63, 0);

  ST({ char c; int :3 A(8); char d; }, 10, 1, 9);
  ST({ char c; int x:3; int :3 A(8); int y:3; char d; }, 12, 4, 9);
  ST({ char c; A(8) int :3; char d; }, 10, 1, 9);
  ST({ char c; int A(8) :3; char d; }, 10, 1, 9);
  ST({ char c; int :0 A(8); char d; }, 9, 1, 8);
  ST({ char c; int x:3; int :0 A(2); char d; }, 8, 4, 4);
  ST({ char c; int x:3; int :0 A(16); char d; }, 20, 4, 16);
  ST({ char c; int :3 A(8) A(16); char d; }, 18, 1, 17);
  ST({ char c; int :3 A(1); char d; }, 3, 1, 2);
  ST({ char c; int :3 A(2); char d; }, 4, 1, 3);
  ST({ char c; int :3 __attribute__((packed)); char d; }, 3, 1, 2);

  ST({ char c; int x:3 A(1); char d; }, 4, 4, 2);
  ST({ char c; int x:3 A(2); char d; }, 4, 4, 3);
  ST({ char c; int x:3 A(8); char d; }, 16, 8, 9);
  ST({ char c; short x:3 A(1); char d; }, 4, 2, 2);
  ST({ char c; int y:3; int x:3 A(2); char d; }, 4, 4, 3);
  ST({ char c; int y:30; int x:3 A(1); char d; }, 12, 4, 9);
  ST({ char c; int y:20; int :9 A(2); char d; }, 8, 4, 6);
  /* a type aligned past its size: a field of a machine mode's width stands where the field before it ends if that is aligned for it, before its own aligned */
  ST({ char c; A8 b:16 A(4); char d; }, 16, 8, 10);
  ST({ char c; A16 b0:1 A(16); S8 b1:8 A(1); S8 b2:16 A(2); char d; }, 48, 16, 34);
  ST({ char c; A8 b:8 A(4); char d; }, 8, 8, 5);

  AL(union U1, 8); AL(union U2, 16); AL(U3, 4); AL(union { char a; } A(8), 8);
  want("sizeof a union", sizeof(union U1) * 10000 + sizeof(union U2) * 100 + sizeof(U3), 81604);
  want("packed and aligned enumerations", sizeof(Q1) * 10000 + sizeof(Q2) * 1000 + sizeof(Q3) * 100 + sizeof(Q4) * 10 + sizeof(struct S5) / 4, 14143);
  AL(A(16) int, 16); AL(A(2) int, 2); AL(A(16) int *, 16); AL(A(8) A(4) char, 4); AL(A(8) enum { l5 }, 8); AL(typeof(A(16) char), 16);
  want("a type name that begins with an attribute", sizeof(__attribute__((vector_size(16))) int) * 100 + sizeof(A(8) char) * 10 + *(A(16) int[2]){7, 8}, 1617);
  AL(L1, 4); AL(L2, 4); AL(L3, 16); AL(k1, 4); AL(k2, 4); AL(struct S6, 8); AL(struct S7, 4); want("lists of declarators", sizeof(struct S6) * 100 + sizeof(struct S7), 1604);
  AL(M1, 8); AL(M2, 8); AL(j1, 8); AL(struct S8, 8); AL(struct S9, 8); AL(M3, 4); AL(M4, 1); AL(enum { h7 } [[gnu::aligned(8)]], 8); want("C23's spelling", sizeof(struct S8) * 100 + sizeof(struct S9), 1616);
  { static enum { i1 } A(8) l1, l2; enum { i2 } A(8) l3 = i2, l4 = i2; typedef enum { i3 } A(8) L4, L5; AL(l1, 4); AL(l2, 4); AL(l3, 4); AL(l4, 4); AL(L4, 4); AL(L5, 4); }
  AL(N1, 8); AL(N2, 16); AL(N3, 2); AL(typeof(*(N1)0), 16); AL(N4, 8); AL(N5, 1); AL(enum N6, 4); AL(typeof(fn1()), 16); AL(typeof(j2), 16); AL(typeof(j3), 8); AL(typeof(*j3), 16); AL(int [[gnu::aligned(16)]] *, 8);
  AL(struct T1, 8); AL(struct T2, 4); AL(struct T3, 1); AL(struct T4, 4); AL(struct T5, 8); AL(struct T6, 1); AL(struct T7, 4);
  want("C23's spelling on the type", sizeof(struct T1) * 1000000 + sizeof(struct T2) * 10000 + sizeof(struct T3) * 100 + sizeof(struct T5), 16040516);
  want("__alignof__ of names", __alignof__(q1) * 100000 + __alignof__(q2) * 10000 + __alignof__(q3) * 1000 + __alignof__(q4) * 100 + __alignof__(q5) * 10 + __alignof__(q6) + __alignof__(q7) * 1000000, 2144412);
  { int l1 A(1), l2 A(2) = 1, *l3 A(4) = &l1; l1 = 1; want("a block's", __alignof__(l1) * 100 + __alignof__(l2) * 10 + __alignof__(l3) + l1 + l2 + *l3 - 3, 124); }
  AL(E1, 4); AL(E2, 8); AL(E3, 8); AL(E4, 8); AL(enum E5, 4); AL(enum E5 A(8), 8);
  AL(v6, 4); AL(v7, 8); AL(v8, 4);
  AL(enum { l1 } A(8), 4); AL(enum { l2 } A(2), 4); AL(enum { l3 } const A(8), 8); AL(enum { l4 } A(16) *, 8); AL(struct { char a; } A(8), 8);
  ST({ char c; enum { m1 } A(8) x; char d; }, 12, 4, 8);
  ST({ char c; enum { m2 } x A(8); char d; }, 16, 8, 12);
  ST({ char c; enum { m3 } A(1) x; char d; }, 12, 4, 8);
  ST({ char c; enum { m4 } A(8) x:3; char d; }, 4, 4, 2);

  struct b { char c; int y:3; int x:3 A(1); char d; } b;
  unsigned char is[4];
  memset(&b, 0, sizeof b);
  b.c = 1, b.y = -1, b.x = -1, b.d = 2;
  memcpy(is, &b, 4);
  want("the bytes", is[0] << 24 | is[1] << 16 | is[2] << 8 | is[3], 0x01070702);
  want("read back", b.x + b.y, -2);
#pragma pack(2)
  ST({ char c; int :3 A(8); char d; }, 4, 1, 3);
#pragma pack()
  return bad;
}
