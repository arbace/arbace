/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-flags
   One word of a value of 64 bits where the other is computed for its carry alone, or not needed (native-carry-1230). Own code. */
typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32;
u32 sum (u64 a, u64 b) { return (a + b) >> 32; }
u32 difference (u64 a, u64 b) { return (a - b) >> 32; }
u32 negated (u64 a) { return -a >> 32; }
u32 out (u32 a, u32 b) { return ((u64) a + b) >> 32; }
u32 borrow (u32 a, u32 b) { return ((u64) a - b) >> 32; }
u32 behind (const u64 *p, const u64 *q) { return (*p + *q) >> 32; }
u32 less (const u64 *p, const u64 *q) { return (*p - *q) >> 32; }
void onto (u32 *to, const u64 *p, u64 a) { *to += (*p + a) >> 32; }
u32 into (u64 *p, u64 a) { *p += a; return *p >> 32; }
u32 away (u64 *p, u64 a) { return (*p -= a) >> 32; }
int asked (u64 a, u64 b, u32 c) { return (a + b) >> 32 == c; }
int zero (u64 a, u64 b) { if ((a - b) >> 32) return 3; return 5; }
int sign (s64 a, s64 b) { return a + b < 0; }
u32 chain (u64 a, u64 b, u64 c) { return (a + b - c) >> 32; }
u32 kept (u64 a, u64 b) { u64 s = a + b; u32 h = s >> 32; if (h & 1) h ^= b; return h; }
u32 up (u64 a) { return (a << 7) >> 32; }
u32 over (u64 a) { return (a << 37) >> 32; }
u32 down (u64 a) { return (a >> 7) >> 32; }
u32 lower (u64 a) { return a >> 7; }
u32 last (u64 a, u64 b) { return ((a + b) << 3) >> 32; }
u32 high (u64 a, u64 b) { return a * b >> 32; }
u32 wide (u32 a, u32 b) { return (u64) a * b >> 32; }
u32 more (u32 a, u32 b, u32 c) { return ((u64) a * b + c) >> 32; }
u32 low (u64 a, u64 b) { return a + b; }
u32 lowdiff (u64 a, u64 b) { return a - b; }
u32 lowneg (u64 a) { return -a; }
u32 lowmul (u64 a, u64 b) { return a * b; }
u32 lowshift (u64 a) { return a << 9; }
u32 words (const u32 *p, int n) { u32 s = 0; while (n--) { u64 t = (u64) s + *p++; s = t + (t >> 32); } return s; }
u32 seconds (u64 a, u32 b, int n) { u32 h = 0; for (int i = 0; i < n; i++) { a += b; h += a >> 32; } return h; }
