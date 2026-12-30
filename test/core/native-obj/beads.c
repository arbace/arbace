/* The zeros before the first and behind the last one of a word, and its bytes the other way round, by the machine's own instructions (__builtin_clz, __builtin_ctz, __builtin_ffs,
   __builtin_bswap and their long ones). Our own writing: beads on a string, black and white.
   nobj-mutant: bits-turned
   nobj-bytes: white_l 75
   nobj-bytes-arm64: white_l 48 */
typedef unsigned long u64; typedef unsigned u32;
int white(u32 s) { return __builtin_clz(s); }
int white_l(u64 s) { return __builtin_clzl(s); }
int white_ll(unsigned long long s) { return 63 - __builtin_clzll(s); }
int behind(u32 s) { return __builtin_ctz(s); }
int behind_l(u64 s) { return __builtin_ctzl(s); }
int behind_ll(unsigned long long s) { return 1 << (__builtin_ctzll(s) & 15); }
int first(int s) { return __builtin_ffs(s); }
int first_l(long s) { return __builtin_ffsl(s); }
u32 turned(u32 s) { return __builtin_bswap32(s); }
u64 turned_l(u64 s) { return __builtin_bswap64(s); }
u32 turned_h(unsigned short s) { return __builtin_bswap16(s) + 1; }
/* a narrower word's upper half is no part of it */
int narrow(u64 s) { return __builtin_clz((u32) s) * 100 + __builtin_ctz((u32) s); }
/* each black bead by its place */
u64 places(u64 s) { u64 sum = 0; while (s) { int at = __builtin_ctzl(s); sum = sum * 7 + at; s &= s - 1; } return sum; }
