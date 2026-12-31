/* A function reached only by its other name, one only by its address in a table, and one by nothing. */
static int body(int n) { return n * 3; }
int other(int n) __attribute__((alias("real")));
int real(int n) { return body(n) + 1; }
int apart(int n) { return n - 1; }
int never(int n) { return apart(n) + real(n); }
static int four(int n) { return n + 4; }
static int (*const table[1])(int) = { four };
int main(void) { return other(2) + table[0](1) == 12 ? 0 : 1; }
