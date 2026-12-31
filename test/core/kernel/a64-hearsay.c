/* An assertion in a function that asks nothing itself, where the answer of another comes to it (doc/core/SPEC.md §15.55): gcc's object names each of the `warning`s, and c2r's own 0 may stand in the way of the call. News in a village. `crier` leaves on the board whether a number is known, and `reader` looks at the board; `aunt`
   is told it by `niece`; `porter` is told nothing, but only `clerk` calls it, and only where the number is known. gcc 15.2 makes each call. Nobody follows the news: `reader`, `aunt` and `porter` have a line because the call stands in their text, and so has `mayor`, who hears nothing from anybody and calls as C does; `niece`, `clerk` and `crier` call no such
   function and have none. The mutant: no line. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-hearsay.o */
/* c2r-accepted: aunt whispered told 1 1 */
/* c2r-accepted: mayor proclaimed told 1 1 */
/* c2r-accepted: porter carried told 1 1 */
/* c2r-accepted: reader posted told 1 1 */
/* c2r-says: ok, told: 4 functions call 4 warning functions gcc kept */
/* c2r-mutant: told-silent */
int tell(int, long);
void posted(void) __attribute__((__warning__("it stands on the board")));
void whispered(void) __attribute__((__warning__("she has it from her niece")));
void carried(void) __attribute__((__warning__("it came with the post")));
void proclaimed(void) __attribute__((__warning__("everybody knows")));
static int board[2];
int crier(long year)
{
	if (year == 1848) board[1] = __builtin_constant_p(year);
	return tell(1, year);
}
int reader(void)
{
	if (board[1]) posted();
	return tell(2, 0);
}
__attribute__((__noinline__)) int aunt(int sure, long year)
{
	if (sure) whispered();
	return tell(3, year);
}
int niece(long year) { return year == 1789 ? aunt(__builtin_constant_p(year), year) : 0; }
__attribute__((__noinline__)) int porter(long weight)
{
	carried();
	return tell(4, weight);
}
int clerk(long weight)
{
	if (weight != 12) return 0;
	return __builtin_constant_p(weight) ? porter(weight) : 1;
}
int mayor(int bells) { if (bells > 3) proclaimed(); return tell(5, bells); }
