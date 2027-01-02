/* Our own writing: 32 bits kept of what is made in 64: with the 64 read again behind it, and not; what goes downwards isn't made in 32.
 * nobj-with: --hosted --place-small --regs body
 * nobj-mutant: peep-narrow-live
 * nobj-mutant: peep-seat-width-1:nowhere
 * nobj-mutant: peep-seat-width-2:nowhere
 */
typedef unsigned long long u64; typedef unsigned u32;
u64 both(u64 a, u64 b) { u64 x = a * b; u64 l = (u32) x; return l * l + x; }
u64 sums(u64 a, u64 b) { u64 x = a + b; u64 l = (u32) x; return (l ^ 5) + (x >> 7); }
u64 cut(u64 a, u64 b) { u32 x = (u32) (a * b + 7); return (u64) x * 3; }
u64 downwards(u64 a, int n) { u32 x = (u32) (a >> 9), y = (u32) ((long long) a >> 40), z = (u32) (a << (n & 63)); return (u64) x + ((u64) y << 1) + z; }
