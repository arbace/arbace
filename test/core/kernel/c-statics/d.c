/* c-statics (a.c's comment): a third internal xdigits, its bytes a.c's, and bits again */
static const char xdigits[] = "0123456789abcdef";
static inline int bits(int v) { return v & 0xff; }
int d_val(void) { return bits(xdigits[1]); }
