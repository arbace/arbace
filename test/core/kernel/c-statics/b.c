/* c-statics (a.c's comment): another internal xdigits (other bytes), an internal shared shadowing a.c's external one, bits */
static const char xdigits[] = "0123456789ABCDEF";
static int shared = 2;
static inline int bits(int v) { return v & 0xff; }
int b_digit(int i) { return bits(xdigits[i]) + shared; }
