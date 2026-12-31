/* A pointer that is known by a comparison (doc/core/SPEC.md §15.55): a librarian is handed a book and looks whether it is the atlas, which is the library's own and never changes. Where it is, gcc 15.2 knows how many leaves it has and keeps the call in `lend` (-O1, -O2, -Os), and in `shelve`, which keeps the comparison in a number first. Whatever was asked of a pointer, but whether it is null, may say what is loaded through any. `take_back` asks whether there is a book at all: the call goes. The mutant has a pointer say nothing. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: lend: an assertion c2r cannot decide */
/* c2r-refused: shelve: an assertion c2r cannot decide */
/* c2r-printed: take_back */
/* c2r-gcc-refuses: call to 'counted' declared with attribute error */
/* c2r-mutant: witness-pointer */
#define ALWAYS static inline __attribute__((__always_inline__))
void counted(void) __attribute__((__error__("the leaves are counted")));
int desk(int);
struct book { int leaves, year; };
static const struct book atlas = { 48, 1911 };
int lend(const struct book *b)
{
	if (b != &atlas) return desk(0);
	if (__builtin_constant_p(b->leaves)) counted();
	return desk(b->leaves);
}
int shelve(const struct book *b)
{
	int ours = b == &atlas;
	if (!ours) return desk(1);
	if (__builtin_constant_p(b->leaves)) counted();
	return desk(b->year);
}
int take_back(const struct book *b)
{
	if (!b) return desk(2);
	if (__builtin_constant_p(b->leaves)) counted();
	return desk(b->leaves);
}
