/* keep: pack(1) */
static int never(void) {
#pragma pack(1)
	return 0; }
struct after { char c; int i; } g;
int f(void) { return sizeof(struct after); }
