/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-shift-logical
   nobj-mutant-i386: i386-zero-extend
   nobj-mutant-i386: i386-regparm
   nobj-mutant-i386: i386-no-save
   nobj-mutant-i386: i386-frame
   Integers of 32 bits and fewer for i386 (k16-1227): each operation, narrow values given, kept, stored and given back, conditions. Own code. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed char s8;
int add (int a, int b) { return a + b; }
int sub (int a, int b) { return a - b; }
int mul (int a, int b) { return a * b; }
u32 umul3 (u32 a) { return a * 3 + a * 10 + a * 64 + a * 100; }
int sdiv (int a, int b) { return b ? a / b : -1; }
int srem (int a, int b) { return b ? a % b : -1; }
u32 udiv (u32 a, u32 b) { return b ? a / b + a / 16 + a / 10 : 1; }
u32 urem (u32 a, u32 b) { return b ? a % b + a % 16 + a % 10 : 1; }
int shifts (int a, int n) { n &= 31; return (a << n) ^ (a >> n) ^ (int) ((u32) a >> n) ^ (a >> 3) ^ (a << 1); }
int bits (int a, int b) { return ((a & b) | (a ^ 0x55)) + ~b - (-a) + (a & 0xff) + (b & 0xffff) + (a | 0x80); }
int s8s (s8 a, u8 b) { return a * 3 + b; }
s8 to8 (int a) { return a + 1; }
u16 to16 (int a) { return a * 7; }
int cmps (int a, int b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | (a < 7) << 6 | (5 > b) << 7; }
int cmpu (u32 a, u32 b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a < 7) << 6 | (5 > b) << 7 | (a - 48 <= 9) << 8; }
int flag (int a, int b) { return (a & 4) && (b & 0x100) ? 3 : !(a & b) ? 5 : a || b; }
struct p { u8 a; s8 b; u16 c; short d; u32 e : 5, f : 11; int g : 9; _Bool h; };
void put (struct p *p, int v) { p->a = v; p->b = v >> 1; p->c = v; p->d = -v; p->e = v; p->f = v >> 3; p->g = v; p->h = v & 6; }
int get (const struct p *p) { return p->a + p->b * 3 + p->c * 5 + p->d * 7 + p->e * 11 + p->f * 13 + p->g * 17 + p->h; }
int narrow (const struct p *p, int n) { return (p->a == 200) + (p->b < -5) * 2 + (p->c > 40000) * 4 + (p->a >= 'a' && p->a <= 'z') * 8 + (p->b == n) * 16; }
int count; u8 small; u16 half;
void update (int n) { count++; count += n; count ^= 0x1000; small += n; small |= 2; half -= 3; half = half << 1; }
int six (int a, int b, int c, int d, int e, int f) { return a + 2 * b + 3 * c + 5 * d + 7 * e + 11 * f; }
int press (int a, int b, int c)
{
	int d = a * b, e = b - c, f = a ^ c, g = d + e, h = e * f, i = g - a, j = h ^ b, k = i + c;
	for (int n = 0; n < 5; n++) { a += d ^ n; b -= e + a; c ^= f + b; d += g; e ^= h; f -= i; g += j; h ^= k; i += a; j -= b; k ^= c; }
	return six (a + d, b + e, c + f, g + h, i + j, k);
}
int elvis (int a, int b) { return a ?: b ?: 9; }
