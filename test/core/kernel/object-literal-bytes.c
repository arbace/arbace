/* Letters past ASCII in string literals under the builtins that are folded (doc/core/SPEC.md §15.85): a literal is its bytes, a character's in UTF-8 and a byte written by number as it stands,
   and each counts once; an order is of unsigned bytes. The size builtins know the size of a literal with a byte that is no character's too (§15.56). A signpost painter's prices, by the byte.
   Judged with object-literal-bytes.main.c. Arbace's own. */
/* c2r-mutant: literal-bytes */
/* c2r-mutant: os-bytes */
#define BYTES(s) ((int)__builtin_strlen(s))
#define ROOM(s) ((int)__builtin_object_size(s, 1))
/* the length of what is written in quotes, by the builtin; of anything else by the painter's own count */
int counted(const char *);
#define QUOTED(s) __builtin_constant_p(__builtin_strlen(s))
#define LETTERS(s) __builtin_choose_expr(sizeof(int) == 4, (int)__builtin_strlen(s), counted(s))
#define LENGTH(s) (QUOTED(s) ? BYTES(s) : counted(s))
int painted(int sign)
{
	switch (sign) {
	case 0: return BYTES("Malmö");
	case 1: return BYTES("Malm\xc3\xb6");
	case 2: return BYTES("Malm\u00f6" " \303\270st");
	case 3: return BYTES(u8"\u2192 A\u00f1o");
	case 4: return BYTES("\377");
	case 5: return BYTES("\x80\0\x81");
	case 6: return LETTERS("Malm\366");
	case 7: return LETTERS("Tromsø " "\342\206\222");
	case 8: return LENGTH("21 °C");
	}
	return -1;
}
int board(int sign)
{
	switch (sign) {
	case 0: return ROOM("Malmö");
	case 1: return ROOM("Malm\xc3\xb6");
	case 2: return ROOM("\377");
	case 3: return ROOM("\x80\0\x81");
	case 4: return ROOM("\xfe\xff" + 1);
	}
	return -1;
}
/* which of two signs comes first in the shop: the sign of the order, and none for two spellings of one name */
int before(int pair)
{
	switch (pair) {
	case 0: return __builtin_memcmp("\xc3", "\xc4", 1) < 0;
	case 1: return __builtin_strncmp("\xe5" "1", "\xe5" "2", 2) < 0;
	case 2: return __builtin_strcmp("\xf6", "z") > 0;
	case 3: return __builtin_strcmp("ö", "\303\266") == 0;
	case 4: return __builtin_memcmp("\xc3\xb6", "\xc3\xa4", 2) > 0;
	case 5: return __builtin_strncmp("\xff\x01", "\xff\x02", 1) == 0;
	}
	return -1;
}
