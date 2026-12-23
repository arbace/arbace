static int f(const short *p) { int s = 0; for (signed char i = 0; p[i] != 0; i++) s += p[i]; return s; }
int main(void) { static short a[256]; for (int i = 0; i < 128; i++) a[128 + i] = 1; return f(a + 128) != 128; }
