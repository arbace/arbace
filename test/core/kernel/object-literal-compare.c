/* Comparisons of string literals (doc/core/SPEC.md §15.85): gcc's front end folds __builtin_strcmp, _strncmp, _memcmp and _strlen of literals at every level,
   and an arm that such a comparison closes, of an if or of ?:, leaves no call in the object. Here a month and a ruler are told by their names, and no_such_month,
   no_such_ruler and no_such_length are defined nowhere: an object that asks for one does not link. Judged against gcc's object of this file, linked with object-literal-compare.main.c.
   Arbace's own. */
/* c2r-mutant: literal-fold */
/* c2r-mutant: literal-bytes */
int no_such_month(void);
void no_such_ruler(void);
void no_such_length(void);
/* the days of a month by its name; of a word that is no month's, the function nobody wrote */
#define DAYS(month, leap) (__builtin_strcmp(month, "february") == 0 ? 28 + !!(leap) \
	: !__builtin_strcmp("april", month) || !__builtin_strcmp("june", month) ? 30 \
	: __builtin_strcmp(month, "may") ? no_such_month() : 31)
long hay(long bales, int leap) { return bales * DAYS("february", leap); }
long oats(long sacks) { return sacks * DAYS("june", 0) - DAYS("april", sacks); }
long straw(long sheaves) { return sheaves - DAYS("may", sheaves); }
/* a length told with its ruler, in tenths of a millimetre */
#define TENTHS(n, ruler) ({ long t = (n); \
	if (__builtin_strcmp(ruler, "inch")) { \
		if (__builtin_strcmp("ell", ruler) == 0) t *= 11430; \
		else no_such_ruler(); \
	} else t = t * 254; \
	t; })
long cloth(long ells, long inches) { return TENTHS(ells, "ell") + TENTHS(inches, "inch"); }
#define NEED(c) do { if (!(c)) no_such_length(); } while (0)
int lengths(int x)
{
	NEED(__builtin_strlen("four") == 4);
	NEED(__builtin_strlen("a\0bc") == 1);
	NEED(!__builtin_strncmp("abc", "abd", 2));
	NEED(__builtin_strncmp("abc", "abd", 3) < 0);
	NEED(!__builtin_strcmp("a\0b", "a\0c"));
	NEED(__builtin_memcmp("a\0b", "a\0c", 3) < 0);
	NEED(__builtin_strcmp("\377", "a") > 0);
	NEED(__builtin_strlen("\377\200x") == 3);
	NEED(__builtin_strlen("µs") == 3);
	NEED(__builtin_strncmp("\377", "\376", 1) > 0);
	return x + 1;
}
/* the values themselves, and one that is no literal's */
int order(int i)
{
	switch (i) {
	case 0: return __builtin_strcmp("a", "c");
	case 1: return __builtin_strcmp("c", "a");
	case 2: return __builtin_strcmp("ab", "a");
	case 3: return __builtin_memcmp("ab", "ac", 1);
	case 4: return (int) __builtin_strlen("");
	case 5: return (int) __builtin_strlen("5 µs, 21 \260C");
	}
	return 9;
}
int given(const char *s) { return !__builtin_strcmp(s, "less"); }
