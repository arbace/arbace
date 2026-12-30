/* The functions that gcc may know behind a pointer are those that the unit's code comes to by name (doc/core/SPEC.md §15.55): said by a body, by a table that a body says, or by the
   table that another name is an alias of. An assertion in one, reached through a const table under its other name, is refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that may fail where gcc inlines cut, halved through a pointer: the call of too_long */
/* c2r-no-undef: too_long */
/* c2r-gcc-refuses: call to 'too_long' declared with attribute error: longer than the board */
/* c2r-mutant: sites-named-by */
/* c2r-mutant: sites-alias */
typedef unsigned long size;
void too_long(void) __attribute__((__error__("longer than the board")));
struct tool { const char *name; size (*use)(size); };
static inline size halved(size n) { if (__builtin_constant_p(n) && n > 8) too_long(); return n / 2; }
const struct tool saw = { "saw", halved };
extern const struct tool lent __attribute__((alias("saw")));
static inline __attribute__((__always_inline__)) size cut(size (*use)(size), size n) { return use(n); }
size board(int c) { return cut(lent.use, 13) + c; }
