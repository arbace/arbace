/* Division as aarch64 does it (doc/core/SPEC.md §15.69): no trap by zero, the quotient 0 and the remainder the dividend, and the least value by -1 itself; of 128 bits
   libgcc's. A division whose zero stands in the C is gcc's trap at -O2. Shares of a load among so many hands. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: a.wrapping_div(b) */
/* c2r-text: a.wrapping_rem(b) */
/* c2r-text: fn div0_i32(_: i32) -> i32 */
/* c2r-no-text: / b */
/* c2r-mutant: div-trap */
/* c2r-mutant: div-zero */
/* c2r-machine: :div-trap */
#define SHARES(name, type) type each_##name(type load, type hands) { return load / hands; } type left_##name(type load, type hands) { return load % hands; }
SHARES(schar, signed char)
SHARES(uchar, unsigned char)
SHARES(short, short)
SHARES(ushort, unsigned short)
SHARES(int, int)
SHARES(uint, unsigned int)
SHARES(long, long)
SHARES(ulong, unsigned long)
SHARES(wide, __int128)
SHARES(uwide, unsigned __int128)
/* an assignment's, the divisor narrower; one after the other; a dividend that is a constant */
long keep(long load, signed char hands) { load /= hands; load %= hands; return load; }
int both(int load, int hands) { return load / hands * 1000 + load % hands; }
int of_seven(int hands) { return 7 / hands * 10 + 7 % hands; }
int by_minus(int load) { return load / -1 + load % -1; }
/* a zero in the C */
int by_none(int load) { return load / 0; }
unsigned long left_by_none(unsigned long load) { load %= 0ul; return load; }
