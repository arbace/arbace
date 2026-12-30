/* keep: pack() */
/* keep: after */
#pragma pack(1)
struct dead { char c;
#pragma pack()
	int i; };
struct after { char c; int i; } g;
int f(void) { return sizeof(struct after); }
