// The C of mach-amd64-compiled.s (doc/core/SPEC.md §46.7): what a compiler makes of whole functions, a part each that a row alone does not show:
// a carry over a loop and flags that a later block reads, structs and scalars on the stack handed on to another function by a jump, a leaf's
// array below the stack pointer, loops made vector code, a switch in code for any address. Compiled by gcc 15.2.0 at its pin:
//   gcc -std=gnu23 -O2 -fPIE -ffreestanding -fbuiltin -fno-stack-protector -fno-asynchronous-unwind-tables -S
typedef unsigned long u64;
typedef struct { long a; int b; char c[12]; } big;
typedef struct { double x; int n; } mixed;
#define NI static __attribute__((noipa))
__asm__(".text\n.globl _start\n.type _start,@function\n_start:\n\txorl %ebp, %ebp\n\tandq $-16, %rsp\n\tcallq main\n\tmovl %eax, %edi\n\tmovl $231, %eax\n\tsyscall\n\thlt\n.size _start,.-_start\n");
static u64 h = 0xcbf29ce484222325;
NI void ck(u64 v) { h = (h ^ v) * 0x100000001b3; h ^= h >> 31; }

NI u64 wide_sum(const u64 *a, const u64 *b, u64 *r, int n) {
  unsigned char c = 0;
  for (int i = 0; i < n; i++) {
    u64 s;
    unsigned char c1 = __builtin_add_overflow(a[i], b[i], &s), c2 = __builtin_add_overflow(s, (u64)c, &r[i]);
    c = c1 | c2;
  }
  return c;
}
NI int order(long a, long b) {
  if (a < b) { ck(a); return -1; }
  if (a == b) { ck(b - 1); return 5; }
  return 1;
}
NI u64 last(int a, int b, int c, int d, int e, int f, int g, big s, mixed m, signed char z) { return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + s.a + s.b + s.c[11] + (int)m.x + m.n + 100 * z; }
NI u64 handed(int a, int b, int c, int d, int e, int f, int g, big s, mixed m, signed char z) { return last(b, a, c, d, f, e, g + 1, s, m, z - 1); }
NI u64 leaf(u64 k) { volatile u64 q[9]; for (int i = 0; i < 9; i++) q[i] = k * i; return q[k % 9] + q[8]; }
NI long lanes(const int *restrict a, const short *restrict b, int *restrict d) {
  long r = 0;
  for (int i = 0; i < 36; i++) d[i] = a[i] > b[i] ? a[i] : b[i];
  for (int i = 0; i < 36; i++) r += d[35 - i] * (i & 3);
  return r;
}
NI u64 pick(u64 a, u64 b) {
  switch (a) {
  case 0: return b + 7;
  case 1: ck(b);
  case 2: return b * 3;
  case 3: return ~b;
  case 4: ck(a); return b >> 3;
  case 5: return b ^ 0x55;
  }
  return 1;
}
int main(void) {
  static u64 a[5] = {~0ul, 5, ~0ul, 1ul << 63, 9}, b[5] = {1, ~5ul, ~0ul, 1ul << 63, 2}, r[5];
  static int x[36], d[36];
  static short y[36];
  ck(wide_sum(a, b, r, 5));
  for (int i = 0; i < 5; i++) ck(r[i]);
  for (int i = -2; i < 3; i++) ck(order(i, 0) + order(1l << 62, i));
  ck(handed(1, 2, 3, 4, 5, 6, 7, (big){1000, -20, "abcdefghijk"}, (mixed){2.5, 9}, 3));
  ck(leaf(13));
  for (int i = 0; i < 36; i++) x[i] = i * 77 % 101 - 50, y[i] = i * 31 % 67 - 30;
  ck(lanes(x, y, d));
  for (int i = 0; i < 8; i++) ck(pick(i, i * 11));
  char t[17];
  for (int i = 0; i < 16; i++) t[i] = "0123456789abcdef"[h >> (60 - 4 * i) & 15];
  t[16] = '\n';
  __asm__ volatile("movl $1, %%eax\n\tsyscall" :: "D"(1L), "S"(t), "d"(17L) : "rax", "rcx", "r11", "memory");
  return 7;
}
