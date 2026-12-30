/* keep: GCC optimize */
static int never(void) {
#pragma GCC optimize ("O0")
	return 0; }
int f(void) { return 0; }
