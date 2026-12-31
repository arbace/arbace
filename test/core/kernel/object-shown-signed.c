/* A question of a size and no other (doc/core/SPEC.md §15.55): a town crier signs what he puts up, and a sheet under eight letters is too small. `slip` puts up his own sheet of four on every day but one that never comes, which gcc 15.2 knows, and keeps the call (-O1, -O2, -Os); c2r's rules for sizes say the unknown there, no `__builtin_constant_p` is asked, and before 2026-12-28 the call went without a word. On `board` it is anybody's wall, nobody knows more, and the call goes. The mutant asks of no such call. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: slip: an assertion c2r cannot decide: the call of too_small under a condition that asks an object's size */
/* c2r-printed: board */
/* c2r-gcc-refuses: call to 'too_small' declared with attribute error */
/* c2r-mutant: sites-sized-alone */
void too_small(void) __attribute__((__error__("no room to sign")));
int written(char *);
int board(char *wall)
{
	if (__builtin_object_size(wall, 0) < 8) too_small();
	return written(wall);
}
int slip(char *wall, int days)
{
	char sheet[4], *on = wall;
	written(sheet);
	days |= 1;
	if (days) on = sheet;
	if (__builtin_object_size(on, 0) < 8) too_small();
	return written(on);
}
