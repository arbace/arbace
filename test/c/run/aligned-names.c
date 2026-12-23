/* ci-run verdict: exit 0. GNU's aligned (and vector_size) where no name stands: on a type name, whose whole type it aligns, a
   pointer's and an array's too, of several the last, a lower one than its type's; on a nameless bit-field, which it moves and
   what follows it, the structure's alignment left; and on a bit-field an alignment lower than its type's. The numbers are gcc
   15.2's. Before c-silent-2-1223 ci read the attributes and dropped the first two, and rounded the last up to the type's.
   Checks itself. */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define A(n) __attribute__((aligned(n)))
typedef int T A(32);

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
