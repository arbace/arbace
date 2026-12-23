static int get_(int x) { return -x; }
static int sign_(int x) { return x < 0 ? -1 : x > 0; }
int get(int) __attribute__((alias("get_")));
int sign(int) __attribute__((alias("sign_")));
