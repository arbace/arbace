/* A pointer that a condition has found to be a known place (doc/core/SPEC.md §15.55): a stable hand carries water to any vessel, and `water` goes on only with the yard's own trough. Past that condition gcc 15.2 has the trough's size, six, for the vessel, and keeps the call (-O2, -Os), where c2r's rules for sizes say the unknown. At `well` nobody said whose vessel it is: the call goes. The mutant takes no condition for one that tells of a size. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: water: an assertion c2r cannot decide */
/* c2r-printed: well */
/* c2r-gcc-refuses: call to 'spilt' declared with attribute error */
/* c2r-mutant: sites-runs-same */
void spilt(void) __attribute__((__error__("the trough is full")));
int fill(char *);
static char trough[6];
int water(char *vessel)
{
	fill(trough);
	if (vessel != trough) return 0;
	if (__builtin_object_size(vessel, 0) == 6) spilt();
	return fill(vessel);
}
int well(char *vessel)
{
	fill(trough);
	if (__builtin_object_size(vessel, 0) == 6) spilt();
	return fill(vessel);
}
