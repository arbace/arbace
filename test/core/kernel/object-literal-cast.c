/* Words read several letters at a time out of string literals (doc/core/SPEC.md §15.3): a literal's pointer cast to another type is that type's, `*(unsigned *)"MINT"` four bytes and not one, `((unsigned short *)"MINT")[1]` the
   second two. A seedsman's drawers, each with a label of letters that is compared as a number.
   Judged with object-literal-cast.main.c. Arbace's own. */
/* c2r-flags: -fno-strict-aliasing */
/* c2r-mutant: literal-cast */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
/* the label's letters as one number, by the width of the drawer's lock */
u64 lock(int width)
{
	switch (width) {
	case 1: return *(u8 *)"\315INT";
	case 2: return *(u16 *)"MINT";
	case 4: return *(u32 *)(void *)"MINT";
	case 8: return *(const volatile u64 *)"MARJORAM";
	}
	return 0;
}
/* a drawer that opens for its own label alone */
int opens(u32 label) { return label == *(const u32 *)"DILL" || label == ((const u32 *)"SAGERUE!")[1]; }
u32 pair(int i) { return *((u16 *)"BASILS" + i) * 65536u + ((u16 *)"FENNEL")[i]; }
/* two letters of a word of wide ones; a signed letter */
int halves(void) { return *(u16 *)L"\x54321" + *(signed char *)"\x81"; }
/* the first letter of the second word */
int second(void) { return *(char *)((u32 *)"DILLMINT" + 1); }
u32 named(void) { return *(u32 *)__func__; }
