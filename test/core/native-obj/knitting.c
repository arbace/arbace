/* The machine's own instruction for a count of zeros or for turned bytes takes its word where it is and leaves its answer where that belongs: either may be in a register that a
   loop holds, and the frame's word is an older one then. The word held, the answer held, both, one place for both. Our own writing: rows of knitting, a stitch a bit.
   nobj-with: --regs body --peep all
   nobj-mutant: bits-frame */
typedef unsigned long u64; typedef unsigned u32;
/* the word changes in the loop, the answer is used up at once */
u32 purls(u64 row, u32 rows) { u32 sum = 0; for (u32 i = 0; i < rows; i++) { row = row * 6364136223846793005ul + i; sum = sum * 3 + (u32) __builtin_clzl(row | 1); } return sum; }
/* the answer lives on from round to round, the word is made for it alone */
int slipped(const u64 *rows, int n) { int last = 1; for (int i = 0; i < n; i++) last = __builtin_ctzl((rows[i] + (u64) last) | 1ul << 63) + last % 5; return last; }
/* both live on */
u64 turned(u64 row, int n) { u64 back = 7; for (int i = 0; i < n; i++) { row += back ^ (u64) i; back = __builtin_bswap64(row); row ^= back >> 3; } return row + back; }
/* the answer in its word's place */
u32 felted(u32 wool, int n) { for (int i = 0; i < n; i++) wool = __builtin_bswap32(wool) + (u32) i * 77u; return wool; }
/* narrow ones, and two in one statement */
int gauge(u32 a, u32 b, int n) { int s = 0; while (n-- > 0) { s += __builtin_clz(a | 1) * 8 - __builtin_ctz(b | 0x80000000u); a = a * 5 + (u32) s; b = b * 9 + (u32) n; } return s; }
/* under a condition, and what stood before it asked after */
u64 mended(u64 row, int n) { u64 was = 0; for (int i = 0; i < n; i++) { u64 old = was; if (row & 2) was = (u64) __builtin_ctzl(row | 1ul << 40); row = row * 3 + was - old; } return row ^ was; }
