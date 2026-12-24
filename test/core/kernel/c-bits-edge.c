/* Bit-fields of 57 to 64 bits that begin off their unit's edge (packed, #pragma pack), stored to beside zeros and beside ones, from a static's initializer
   too: each road (the evaluator, cgo, c2r, native) prints the record's bytes against ci's run (c-silent-3-1223: a field of 64 bits cleared
   its lower neighbour's, unseen, the rows storing into zeros alone). The records have no
   padding bits, which cgo's copy by members leaves out. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>

struct __attribute__((packed)) p { char a : 3; unsigned long f : 64; char b : 5; };
#pragma pack(4)
struct q { int a : 22; long f : 64; unsigned b : 10; };
#pragma pack(1)
struct r { _Bool a : 1; long long f : 58; unsigned long g : 64; unsigned char h : 5; };
#pragma pack()

static struct p sp = { -1, 0x123456789abcdef0, 9 };
static struct q sq = { -1, -2, 1023 };
static struct r sr = { 1, -3, 0xfedcba9876543210, 21 };

static void show(const char *n, const void *s, int k) {
  const unsigned char *b = s;
  printf("%s", n);
  for (int i = 0; i < k; i++) printf(" %02x", b[i]);
  printf("\n");
}

int main(void) {
  show("sp", &sp, sizeof sp), show("sq", &sq, sizeof sq), show("sr", &sr, sizeof sr);
  for (int fill = 0; fill < 256; fill += 255) {
    struct p x;
    struct q y;
    struct r z;
    memset(&x, fill, sizeof x), memset(&y, fill, sizeof y), memset(&z, fill, sizeof z);
    x.f = 0x123456789abcdef1, show("x.f", &x, sizeof x);
    y.f = -0x123456789abcdef1, show("y.f", &y, sizeof y);
    z.g = 0x6dcba98765432106, show("z.g", &z, sizeof z);
    z.f = 0x1234567, show("z.f", &z, sizeof z);
    x.f += 0x2d, y.f ^= 0x5a5a, z.g -= 9;
    x.b = 5, y.b++, z.a = !z.a;
    show("x", &x, sizeof x), show("y", &y, sizeof y), show("z", &z, sizeof z);
    printf("%lx %lx %llx %lx %d %d %d\n", (unsigned long)x.f, (long)y.f, (long long)z.f, (unsigned long)z.g, x.a, y.a, z.a);
    sp = x, sq = y, sr = z;
    show("sp", &sp, sizeof sp), show("sq", &sq, sizeof sq), show("sr", &sr, sizeof sr);
  }
  return 0;
}
