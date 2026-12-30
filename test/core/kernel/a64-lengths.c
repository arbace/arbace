/* A length that goes with the answer about its own word (doc/core/SPEC.md §15.56, letters-asked): `panel` has two words, and what gcc knows of one says nothing of the other. The right one is carved if gcc has its first letter, and the brass left over for the left one is reckoned from both their lengths there: of
   `shopfront`'s owner the running program counts the letters, for the call can only hand a 0 that means nothing, while `mill` has two words in quotes. Behind another word's answer the length stays a call, even in `mill`, where gcc has the number: rustc's object may name strlen here.
   The names say of each word by itself what gcc did: `arcade` holds no `paint_brush`, which proves its right words and nothing of its left ones, for one of those is a crest whose letters gcc knows and c2r doesn't say. A signwriter's. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-lengths.o */
/* c2r-text: as *mut u8, false, true, 6) */
/* c2r-text: as *mut u8, true, true, 4) */
/* c2r-text: strlen(left) */
/* c2r-no-text: strlen(right) */
/* c2r-proof: shopfront panel 2 names chisel */
/* c2r-proof: mill panel 1 names gold_leaf */
/* c2r-proof: mill panel 2 names chisel */
/* c2r-proof: arcade panel 1 open gold_leaf */
/* c2r-proof: arcade panel 2 names chisel */
/* c2r-proof: arcade panel 2 names chisel */
/* c2r-mutant: ck-length */
/* c2r-mutant: ck-length-any */
/* c2r-mutant: ck-apart */
#define KNOWN(x) __builtin_constant_p(x)
int chisel(int, int);
int paint_brush(int, const char *);
int gold_leaf(int, int);
int white_wash(int, const char *);
static inline __attribute__((always_inline)) int panel(int wall, const char *left, const char *right)
{
	int brass = wall & 7;
	if (KNOWN(*right)) {
		brass += (int) __builtin_strlen(right) * 20;
		brass -= (int) __builtin_strlen(left);
		brass = chisel(brass, *right);
	} else
		brass += paint_brush(wall, right);
	if (KNOWN(*left)) brass ^= gold_leaf(wall, *left); else brass ^= white_wash(wall, left);
	return brass;
}
int shopfront(int wall, const char *owner) { return panel(wall, owner, "Bakery"); }
int mill(int wall) { return panel(wall, "Old", "Mill"); }
static const char crest[] = "Anchor";
int arcade(int wall) { return panel(wall, "Inn", "Fish") + panel(wall + 1, crest, "Bread") * white_wash(wall, crest); }
int anybody(int wall, const char *owner, const char *trade) { return panel(wall, owner, trade); }
