/* Words read several letters at a time out of string literals (doc/core/SPEC.md §15.3): a literal's pointer cast to another type is that type's, `*(unsigned *)"MINT"` four bytes and not one, `((unsigned short *)"MINT")[1]` the
   second two. A seedsman's parcels and beds, reckoned up from the letters of their names.
   Judged with object-literal-cast.main.c. Arbace's own. */
/* c2r-flags: -fno-strict-aliasing */
/* c2r-mutant: literal-cast */
/* c2r-mutant: literal-void */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
/* a parcel's seal: the plot's number stirred with the names of what it holds, read by eight letters, four, two and one */
u64 seal(u64 plot)
{
	u64 s = plot ^ *(const volatile u64 *)"MARJORAM";
	s = s * 3 + *(u32 *)(void *)"MINT";
	s = s * 5 - *(u16 *)"RUE";
	return s * 7 + *(u8 *)"\315INT";
}
/* the sum for the beds sown, a bit for each, every bed weighing its four letters */
u64 sown(u32 beds)
{
	u64 sum = 0;
	for (int bed = 0; beds; bed++, beds >>= 1)
		if (beds & 1)
			sum = sum * 9 + ((const u32 *)"SAGEDILLLEEKKALE")[bed];
	return sum;
}
u32 pair(int i) { return *((u16 *)"BASILS" + i) * 65536u + ((u16 *)"FENNEL")[i]; }
/* two letters of a word of wide ones; a signed letter */
int halves(void) { return *(u16 *)L"\x54321" + *(signed char *)"\x81"; }
/* the first letter of the second word */
int second(void) { return *(char *)((u32 *)"DILLMINT" + 1); }
/* the second byte of a wide letter: a void pointer steps by bytes */
int inside(void) { return *(u8 *)((void *)L"\x54321" + 1); }
u32 named(void) { return *(u32 *)__func__; }
