/* ci-run verdict: exit 0. An access across two adjacent mappings (the 12-22 sweep's row 21, review-cr12-regs2-1222): the
   last bytes of one anonymous mapping and the first of the next, mapped at its end with MAP_FIXED, read and written as one
   object, as the machine does through its pages (gcc's run reads it; ci faulted, status 139, its memory finding no one
   slab that holds the whole access). Stores and loads of 2, 4 and 8 bytes, a double, memcpy and memset across the seam.
   Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, unsigned long long got, unsigned long long exp) {
  if (got != exp) { printf("BAD %s: %llx, want %llx\n", what, got, exp); bad = 1; } else printf("%s: %llx\n", what, got);
}
int main(void) {
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (p == MAP_FAILED) return 2;
  void *q = mmap(p + 4096, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  if (q != p + 4096) return 3;
  long *l = (long *)(p + 4092); *l = 0x1122334455667788; want("8 bytes", (unsigned long long)*l, 0x1122334455667788ull);
  want("its low half, before the seam", *(unsigned *)(p + 4092), 0x55667788);
  want("its high half, after the seam", *(unsigned *)(p + 4096), 0x11223344);
  unsigned *u = (unsigned *)(p + 4094); *u = 0xa1b2c3d4; want("4 bytes", *u, 0xa1b2c3d4);
  unsigned short *h = (unsigned short *)(p + 4095); *h = 0xbeef; want("2 bytes", *h, 0xbeef);
  double *d = (double *)(p + 4090); *d = 1.5; want("a double", (unsigned long long)(*d * 2), 3);
  char src[16]; for (int i = 0; i < 16; i++) src[i] = (char)(i + 1);
  memcpy(p + 4088, src, 16); want("memcpy", (unsigned char)p[4088] + ((unsigned char)p[4103] << 8), 0x1001);
  char back[16]; memcpy(back, p + 4088, 16); want("memcpy back", (unsigned char)back[7] + ((unsigned char)back[8] << 8), 0x0908);
  memset(p + 4090, 0x5a, 12); want("memset", (unsigned char)p[4090] + ((unsigned char)p[4101] << 8), 0x5a5a);
  want("memset's end kept", (unsigned char)p[4102], 15);
  return bad;
}
