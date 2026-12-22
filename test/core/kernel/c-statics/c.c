/* c-statics (a.c's comment): a static function xdigits, an internal count, a static twice of another body than a.c's */
static int xdigits(void) { return 3; }
static int count = 20;
static int twice(int v) { return v + v + 1; }
int c_val(void) { return twice(xdigits()) + count; }
