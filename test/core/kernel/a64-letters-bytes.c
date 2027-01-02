/* Words in quotes with bytes above 127, and how long they are (doc/core/SPEC.md §15.56, letters-asked). A label printer knows bytes, no letters: each is six dots wide, and a word has four dots of margin. `measured` feeds the strip by a word's whole width in one number where gcc knows
   the word, and the margin, then byte by byte, where it doesn't; of the words nothing is kept but the width. A letter of two or three bytes in UTF-8 counts as so many, a byte written by its number as one: the call hands 1 and that length. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-letters-bytes.o */
/* c2r-proof: glasses measured 1 names strip_fed */
/* c2r-proof: price measured 1 names strip_fed */
/* c2r-proof: room measured 1 names strip_fed */
/* c2r-proof: rule measured 1 names strip_fed */
/* c2r-text: as *mut u8, true, 7) */
/* c2r-text: as *mut u8, true, 8) */
/* c2r-text: as *mut u8, true, 4) */
/* c2r-text: wrapping_add(2usize), true, 5) */
/* c2r-text: measured(strip, name, false, 0) */
/* c2r-no-text: strlen */
/* c2r-mutant: ck-text-ascii */
struct strip;
void strip_fed(struct strip *, unsigned long dots);
void margin_fed(struct strip *, int dots);
void byte_fed(struct strip *, unsigned char byte);
static inline __attribute__((always_inline)) void measured(struct strip *strip, const char *word)
{
	if (__builtin_constant_p(word[1])) {
		strip_fed(strip, 6 * __builtin_strlen(word) + 4);
	} else {
		margin_fed(strip, 4);
		for (int at = 0; word[at]; at++)
			byte_fed(strip, word[at]);
	}
}
void glasses(struct strip *strip) { measured(strip, "Gl\u00e4ser"); }
void price(struct strip *strip) { measured(strip, "\u20ac 3.50"); }
void room(struct strip *strip) { measured(strip, "N\xb0 7"); }
void rule(struct strip *strip) { measured(strip, "\u00a7\u00a7 12" + 2); }
void customer(struct strip *strip, const char *name) { measured(strip, name); }
