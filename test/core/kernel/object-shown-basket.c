/* What the type of a function says (doc/core/SPEC.md §15.55): `weave` is a name for functions that give as many bytes as they are asked for, and `basket` is declared by that name, with no word of its own. gcc 15.2 has the size of what it gives, nine, and keeps the call in `carry` (-O1, -O2, -Os). `sack` is declared by itself and says nothing: in `drag` the call goes. The mutant asks for a declaration's own words alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: carry: an assertion c2r cannot decide */
/* c2r-printed: drag */
/* c2r-gcc-refuses: call to 'heavy' declared with attribute error */
/* c2r-mutant: witness-typed */
void heavy(void) __attribute__((__error__("nine apples")));
typedef char *weave(unsigned long) __attribute__((__alloc_size__(1)));
weave basket;
char *sack(unsigned long);
int lift(char *);
int carry(void)
{
	char *held = basket(9);
	if (__builtin_object_size(held, 0) == 9) heavy();
	return lift(held);
}
int drag(void)
{
	char *held = sack(9);
	if (__builtin_object_size(held, 0) == 9) heavy();
	return lift(held);
}
