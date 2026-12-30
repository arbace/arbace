#include <stdio.h>
typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32;
struct debt { u64 owed; u32 months; u64 paid; };
u64 add (u64, u64), sub (u64, u32), mul (u64, u64), bits (u64, u64), shifts (u64), left (const struct debt *, int), passes (int, int, u64), number (const char *); s64 neg (s64), sar (s64), made (int, u32); int cmps (s64, s64), cmpu (u64, u64); u32 cut (u64);
static const u64 v[] = { 0, 1, 5, 0xffffffff, 0x100000000ULL, 0x7fffffffffffffffULL, 0x8000000000000000ULL, ~0ULL, 0x123456789abcdef0ULL, 0xffffffff00000000ULL, 0x80000000 };
int main (void)
{
	int n = sizeof v / sizeof *v; u64 h; static const struct debt ds[] = { { 5000000000ULL, 12, 3999999999ULL }, { 77, 3, 78 }, { ~0ULL, 2, 5 } };
#define SHOW(name, x) do { h = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { u64 a = v[i], b = v[j]; (void) b; h = h * 31 + (u64) (x); } printf ("%s %x %x\n", name, (u32) (h >> 32), (u32) h); } while (0)
	SHOW ("add", add (a, b)); SHOW ("sub", sub (a, b)); SHOW ("mul", mul (a, b)); SHOW ("bits", bits (a, b)); SHOW ("neg", neg (a)); SHOW ("cmps", cmps (a, b)); SHOW ("cmpu", cmpu (a, b));
	SHOW ("shifts", shifts (a)); SHOW ("sar", sar (a)); SHOW ("passes", passes (a, b, b)); SHOW ("cut", cut (a)); SHOW ("made", made (a, b)); SHOW ("left", left (ds, 3)); SHOW ("number", number ("12345678901234567890"));
	return 0;
}
