#include <stdio.h>
typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32;
u32 sum (u64, u64), difference (u64, u64), negated (u64), out (u32, u32), borrow (u32, u32), behind (const u64 *, const u64 *), less (const u64 *, const u64 *), chain (u64, u64, u64), kept (u64, u64),
  up (u64), over (u64), down (u64), lower (u64), last (u64, u64), high (u64, u64), wide (u32, u32), more (u32, u32, u32), low (u64, u64), lowdiff (u64, u64), lowneg (u64), lowmul (u64, u64), lowshift (u64),
  words (const u32 *, int), seconds (u64, u32, int);
u32 into (u64 *, u64), away (u64 *, u64); void onto (u32 *, const u64 *, u64); int asked (u64, u64, u32), zero (u64, u64), sign (s64, s64);
static const u64 v[] = { 0, 1, 5, 0xffffffff, 0x100000000ULL, 0x7fffffffffffffffULL, 0x8000000000000000ULL, ~0ULL, 0x123456789abcdef0ULL, 0xffffffff00000000ULL, 0x80000000 };
static u32 onto_ (u64 a, u64 b) { u32 t = 9; onto (&t, &a, b); return t; }
static u32 into_ (u64 a, u64 b) { u32 h = into (&a, b); h = h * 31 + (u32) a; h ^= away (&a, b >> 3); return h * 31 + (u32) (a >> 32) + (u32) a; }
int main (void)
{
	int n = sizeof v / sizeof *v; u64 h; static const u32 ws[] = { ~0u, 1, 0x80000000, 0x80000001, 7, ~0u, ~0u };
#define SHOW(name, x) do { h = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { u64 a = v[i], b = v[j]; (void) b; h = h * 31 + (u32) (x); } printf ("%s %x %x\n", name, (u32) (h >> 32), (u32) h); } while (0)
	printf ("one %x %x %x\n", sum (0xffffffff, 1), difference (0, 1), negated (1));
	SHOW ("sum", sum (a, b)); SHOW ("difference", difference (a, b)); SHOW ("negated", negated (a)); SHOW ("out", out (a, b)); SHOW ("borrow", borrow (a, b)); SHOW ("behind", behind (&a, &b)); SHOW ("less", less (&a, &b));
	SHOW ("onto", onto_ (a, b)); SHOW ("into", into_ (a, b)); SHOW ("asked", asked (a, b, b >> 32)); SHOW ("zero", zero (a, b)); SHOW ("sign", sign (a, b)); SHOW ("chain", chain (a, b, a >> 1)); SHOW ("kept", kept (a, b));
	SHOW ("up", up (a)); SHOW ("over", over (a)); SHOW ("down", down (a)); SHOW ("lower", lower (a)); SHOW ("last", last (a, b)); SHOW ("high", high (a, b)); SHOW ("wide", wide (a, b)); SHOW ("more", more (a, b, b >> 32));
	SHOW ("low", low (a, b)); SHOW ("lowdiff", lowdiff (a, b)); SHOW ("lowneg", lowneg (a)); SHOW ("lowmul", lowmul (a, b)); SHOW ("lowshift", lowshift (a)); SHOW ("words", words (ws, 7)); SHOW ("seconds", seconds (a, b, 5));
	return 0;
}
