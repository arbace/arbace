/* How much of a word anything asks for: the count of a shift, what a narrow store writes, a sum that is cut to an int again need no widening before them; a shift to the right, a
   comparison, a division, an address and a call do. Our own writing: a mill's spools of thread, by colour and length.
   nobj-with: --regs body --peep all
   nobj-mutant-arm64: peep-asked-shift
   nobj-mutant: peep-one-result
   nobj-no-line-arm64: and.*(63|0x3f)
   nobj-bytes-arm64: hank 24 */
typedef unsigned long u64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16; typedef signed char s8;
struct spool { u8 colour; s8 twist; u16 metres; int weight; u32 row; long all; };
extern long wind(long, int, u32);
/* a thread cut off by TOP bits at one end and by LOW at the other, and tied to what is held already */
int hank(u64 thread, int top, int low, u32 held) { return (int) ((u32) ((long) (thread << top) >> (top + low)) + held); }
u64 skein(u64 thread, int top, int low, u64 held) { return (thread << top >> (top + low)) + held; }
u32 knots(u32 a, int n) { return a << (n & 31) | a >> (-n & 31); }
void fill(struct spool *s, long a, int b) { s->colour = a + b; s->twist = (int) a * 3 - b; s->metres = (u16) ((a ^ b) + 5); s->weight = (int) a + b * 7; s->row = (u32) (a - b) + 9; s->all = (int) (a + b) + (long) (u32) (a * 3) + (s8) (a + 1) + (u8) (b - 2); }
/* both ends of a thread, given back in two registers */
struct ends { long from, to; };
struct ends ends(int from, int len) { struct ends e = { from, (int) ((u32) from + (u32) len) }; return e; }
int slid(int a, int b, int n) { return (int) ((u32) a + (u32) b) >> (n & 31); }
/* the sum of two ints is one again, and only then halved, compared, divided, an index */
int half(int a, int b) { return (int) ((u32) a + (u32) b) >> 1; }
u32 half_u(u32 a, u32 b) { return (a + b) >> 1; }
int longer(int a, int b, int c) { return (int) ((u32) a + (u32) b) < c; }
int parts(int a, u32 b) { return (int) ((u32) a * 5u) / 7 + (int) ((b + 3u) / 7u); }
long pick(const long *row, u32 a, int b) { return row[(u32) (a + (u32) b) & 7u] + row[(u8) (a * 3) >> 6]; }
long next(long a, long b) { return wind(a - (u32) b, (int) a * 3, (u32) b + 1) + (int) (a + b); }
u64 all(u64 thread, int n) { u64 s = 0; for (int i = 0; i < n; i++) { s += (u64) (u8) (thread >> (i * 8)) << (i & 63); s ^= (u32) (s + i); s += (int) (s - (u64) i) >> 3; } return s; }
/* 63 bits: asked by a shift whose answer is cut to an int, where a mask of so many is none and one of 62 still is; and a field of so many in a constant */
u32 shade(u64 dye) { return (u32) ((dye & 0x7fffffffffffffff) >> 31); }
u32 tint(u64 dye) { return (u32) ((dye & 0x3fffffffffffffff) >> 31); }
struct bale { u64 length : 63, dyed : 1; }; struct bale bales[2] = { { 0x7123456789abcdef, 0 }, { 5, 1 } };
u64 length(int i) { return (u64) bales[i].length * 2 + (u64) bales[i].dyed; }
