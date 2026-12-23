static int f(const int *p) { int s = 0; signed char i = 0; do { s += p[i]; i++; } while (i != 0); return s; }
int main(void) { static int a[256]; a[0] = 7; a[255] = 1; return f(a + 128) != 8; }
