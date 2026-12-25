/* rt.h: what the ten programs share, no libc. write(2) and exit(2) by ecall (64, 93); a few printers; the memory functions gcc
   may call on its own (struct copies, loops it turns into memset or memcpy), kept from being turned into calls of themselves.
   _start sets gp (the linker's relaxation may make accesses gp-relative), calls main and exits with its value. */
typedef unsigned long u64;
typedef long i64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long size_t;

static inline long sys3(long n, long x, long y, long z) {
  register long a0 __asm__("a0") = x;
  register long a1 __asm__("a1") = y;
  register long a2 __asm__("a2") = z;
  register long a7 __asm__("a7") = n;
  __asm__ volatile ("ecall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a7) : "memory");
  return a0;
}
static void put_buf(const char *s, long n) { sys3(64, 1, (long)s, n); }
static void put_str(const char *s) { long n = 0; while (s[n]) n++; put_buf(s, n); }
static void put_ch(char c) { put_buf(&c, 1); }
static void put_nl(void) { put_ch('\n'); }
static void put_u(u64 v) { char b[24]; int i = 24; do { b[--i] = (char)('0' + v % 10); v /= 10; } while (v); put_buf(b + i, 24 - i); }
static void put_d(i64 v) { if (v < 0) { put_ch('-'); put_u(-(u64)v); } else put_u((u64)v); }
static void put_x(u64 v) {
  char b[20]; int i = 20;
  do { b[--i] = "0123456789abcdef"[v & 15]; v >>= 4; } while (v);
  b[--i] = 'x'; b[--i] = '0'; put_buf(b + i, 20 - i);
}

#define NOLIB __attribute__((used, noinline, optimize("no-tree-loop-distribute-patterns")))
NOLIB void *memcpy(void *d, const void *s, size_t n) { u8 *p = d; const u8 *q = s; while (n--) *p++ = *q++; return d; }
NOLIB void *memmove(void *d, const void *s, size_t n) {
  u8 *p = d; const u8 *q = s;
  if (p < q) while (n--) *p++ = *q++; else { p += n; q += n; while (n--) *--p = *--q; }
  return d;
}
NOLIB void *memset(void *d, int c, size_t n) { u8 *p = d; while (n--) *p++ = (u8)c; return d; }
NOLIB int memcmp(const void *a, const void *b, size_t n) {
  const u8 *p = a, *q = b;
  for (; n; n--, p++, q++) if (*p != *q) return *p < *q ? -1 : 1;
  return 0;
}

int main(void);
__asm__(".pushsection .text\n"
        ".globl _start\n"
        "_start:\n"
        ".option push\n"
        ".option norelax\n"
        "  la gp, __global_pointer$\n"
        ".option pop\n"
        "  call main\n"
        "  li a7, 93\n"
        "  ecall\n"
        ".popsection\n");
