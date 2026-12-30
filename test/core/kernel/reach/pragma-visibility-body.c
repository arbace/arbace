/* keep: push(hidden) */
static int never(void) {
#pragma GCC visibility push(hidden)
	return 0; }
int f(void) { return 0; }
#pragma GCC visibility pop
