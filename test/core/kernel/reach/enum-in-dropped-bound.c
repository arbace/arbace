/* keep: ZA = 5 */
static int never[sizeof(enum { ZA = 5 })];
int f(void) { return ZA; }
