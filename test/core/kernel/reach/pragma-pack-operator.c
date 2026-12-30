/* keep: pack(1) */
_Pragma("pack(1)") struct dead { char c; int i; };
struct after { char c; int i; } g;
int f(void) { return sizeof(struct after); }
