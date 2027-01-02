/* Our own writing: the byte of a fill, given as another type's value: C makes it an int first, so -3.0 fills with 253 and 70000.0L with 112, on both machines. In one step each has
 * its own fault: arm64's conversion to an unsigned type gives 0 for the first (x86-64's the right byte), and x86-64's of a long double to a byte is x87's to 16 bits, which gives 0
 * for the second. Of a constant's few bytes, of many, of a size known when it runs; the value known, and not.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: fill-straight
 * nobj-mutant: fill-truth
 * nobj-mutant-arm64: fill-truth
 * nobj-mutant-arm64: fill-straight
 */
extern int seen(const void *, int);
int few(void) { char at[8]; __builtin_memset(at, -3.0, 8); return seen(at, 8); }
int runs(double by) { char at[11]; __builtin_memset(at, by, 11); return seen(at, 11); }
int single(float by) { char at[24]; __builtin_memset(at, by * 2, sizeof at); return seen(at, 24); }
int wider(long double by) { char at[16]; __builtin_memset(at, by, 16); return seen(at, 16); }
int plain(long long by, unsigned char low, _Bool on) { char at[12]; __builtin_memset(at, by, 4); __builtin_memset(at + 4, low, 4); __builtin_memset(at + 8, on, 4); return seen(at, 12); }
int sized(double by, int n) { char at[90] = { 0 }; __builtin_memset(at + 1, by, n); return seen(at + 1, n); }
int longest(int by) { char at[24]; long double d = by; __builtin_memset(at, d, 24); return seen(at, 24); }
