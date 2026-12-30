/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-carry
   Integers of 64 bits for i386 (k16-1227): sums, products, comparisons, shifts by a constant, as arguments, results and members. Own code. */
typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32;
u64 add (u64 a, u64 b) { return a + b - 5; }
u64 sub (u64 a, u32 b) { return a - b; }
u64 mul (u64 a, u64 b) { return a * b; }
u64 bits (u64 a, u64 b) { return ((a & b) | (a ^ 0x1234567890ULL)) ^ ~b; }
s64 neg (s64 a) { return -a; }
int cmps (s64 a, s64 b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5; }
int cmpu (u64 a, u64 b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | !a << 4; }
u64 shifts (u64 a) { return (a << 1) ^ (a << 32) ^ (a << 45) ^ (a >> 3) ^ (a >> 32) ^ (a >> 63); }
s64 sar (s64 a) { return (a >> 1) ^ (a >> 32) ^ (a >> 40); }
struct debt { u64 owed; u32 months; u64 paid; }; u64 left (const struct debt *p, int n) { u64 all = 7; while (n--) { if (p[n].paid >= p[n].owed) all ^= p[n].months; else all += (p[n].owed - p[n].paid) * p[n].months; } return all; }
u64 later (int a, u64 b, int c) { return b + a - c; }
u64 passes (int a, int b, u64 c) { return later (a, c, b) + later (b, c + 1, a); }
u32 cut (u64 a) { return a; }
s64 made (int a, u32 b) { return (s64) a + b; }
u64 number (const char *s) { u64 n = 0; for (; *s; s++) n = n * 10 + (*s - '0'); return n; }
