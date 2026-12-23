/* mach-amd64-undef-bits.s's source (doc/core/SPEC.md §46.8): registers of which a part has no defined value, and nothing needs that part. Each function below
   is entered after a system call, which leaves r11 without a value, and has r11 as gcc and libgcc use it. gcc 15.2.0 -O2 -fno-pie. */
typedef unsigned long u64;
typedef unsigned __int128 u128;
__asm__(".text\n\t.globl\t_start\n_start:\n\txorl\t%ebp, %ebp\n\tandq\t$-16, %rsp\n\tcall\tmain\n\tmovl\t%eax, %edi\n\tmovl\t$60, %eax\n\tsyscall\n");
#define NI __attribute__((noipa))
NI static void put(u64 v) {
  char t[17];
  for (int i = 0; i < 16; i++) t[i] = "0123456789abcdef"[v >> (60 - 4 * i) & 15];
  t[16] = '\n';
  __asm__ volatile("movl\t$1, %%eax\n\tsyscall" :: "D"(1L), "S"(t), "d"(17L) : "rax", "rcx", "r11", "memory");
}
/* a system call and nothing else: what is called next finds r11 without a value */
NI static void none(void) { long r; __asm__ volatile("movl\t$39, %%eax\n\tsyscall" : "=a"(r) :: "rcx", "r11"); }
#define IN_R11(k) register u64 k __asm__("r11")
/* the zeros above a's first bit: bsr leaves r11 as it was for 0, which it is not given, as in libgcc's __divti3 and __modti3 */
NI static u64 above(u64 a) {
  IN_R11(k);
  __asm__("bsrq\t%1, %0\n\txorl\t$63, %k0" : "=r"(k) : "r"(a) : "cc");
  return k;
}
/* a / b by the first bit of b's upper half */
NI static u128 divide(u128 a, u128 b, u128 *rest) {
  u64 bh = b >> 64, bl = b, ah = a >> 64, al = a, q, r;
  if (!bh) {
    u64 qh = ah / bl; ah %= bl;
    __asm__("divq\t%4" : "=a"(q), "=d"(r) : "0"(al), "1"(ah), "r"(bl) : "cc");
    *rest = r;
    return (u128)qh << 64 | q;
  }
  if (a < b) { *rest = a; return 0; }
  none();
  u64 k = above(bh);
  if (k == 0) { *rest = a - b; return 1; }
  u128 n = b << k; u64 a2 = ah >> (64 - k); u128 a1 = a << k;
  __asm__("divq\t%4" : "=a"(q), "=d"(r) : "0"((u64)(a1 >> 64)), "1"(a2), "r"((u64)(n >> 64)) : "cc");
  u128 p = (u128)q * (u64)n, left = (u128)r << 64 | (u64)a1;
  if (p > left) { q--; p -= n; }
  *rest = (left - p) >> k;
  return q;
}
NI static __int128 divs(__int128 a, __int128 b) { u128 r, q = divide(a < 0 ? -(u128)a : a, b < 0 ? -(u128)b : b, &r); return (a < 0) != (b < 0) ? -q : q; }
NI static __int128 mods(__int128 a, __int128 b) { u128 r; divide(a < 0 ? -(u128)a : a, b < 0 ? -(u128)b : b, &r); return a < 0 ? -r : r; }
/* a part written, the whole combined, the part taken */
NI static u64 part(u64 a, u64 b) {
  IN_R11(k);
  __asm__("testq\t%1, %1\n\tsetne\t%b0\n\torl\t%k2, %k0\n\tmovzbl\t%b0, %k0" : "=&r"(k) : "r"(a), "r"(b) : "cc");
  return k * 3;
}
/* the part without a value shifted out at the top; shifted out at the bottom after it was moved there; cut by a constant; under a signed cut; set by one */
NI static u64 shifts(u64 a) {
  IN_R11(k); u64 r;
  __asm__("movb\t%b1, %b0\n\tshlq\t$56, %0" : "=&r"(k) : "q"(a) : "cc");
  r = k;
  __asm__("movb\t%b1, %b0\n\tshll\t$24, %k0\n\tsarl\t$24, %k0" : "=&r"(k) : "q"(a) : "cc");
  r ^= k;
  return r;
}
NI static u64 cuts(u64 a) {
  IN_R11(k); u64 r;
  __asm__("movb\t%b1, %b0\n\tandl\t$0x7f, %k0" : "=&r"(k) : "q"(a) : "cc");
  r = k;
  __asm__("movw\t%w1, %w0\n\taddl\t$77, %k0\n\tmovswq\t%w0, %0" : "=&r"(k) : "r"(a) : "cc");
  r = r * 5 + k;
  __asm__("movw\t%w1, %w0\n\torq\t$-65536, %0" : "=&r"(k) : "r"(a) : "cc");
  return r * 7 ^ k;
}
int main(void) {
  static const __int128 vs[] = {(__int128)0x0123456789abcdefL << 64 | 0xfedcba9876543210uL, -((__int128)77 << 70) - 5, (__int128)3 << 64 | 9, -(__int128)12345678901234567L, 7, (__int128)1 << 126};
  u64 h = 1;
  for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) {
    if (i % 3 == 0) put(h);
    __int128 q = divs(vs[i], vs[j]), r = mods(vs[i], vs[j]);
    h = (h ^ (u64)q) * 0x100000001b3; h ^= (u64)(q >> 64) + (u64)r * 3 + (u64)(r >> 64); h ^= h >> 29;
  }
  put(h);
  for (u64 i = 0; i < 9; i++) {
    none(); h = h * 31 + part(i & 3, i * 1000003);
    none(); h ^= shifts(h);
    none(); h += cuts(h >> 3);
    put(h);
  }
  put(h);
  return 9;
}
