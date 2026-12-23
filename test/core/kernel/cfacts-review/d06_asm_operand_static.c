static int g = 1;
static int f(const int *p) { int s = *p; __asm__("movl $9, %0" : "=m"(g)); return s * 10 + *p; }
static int h(const int *p) { int s = *p; (void)sizeof(int[g = 8]); return s * 10 + *p; }
int main(void) { return f(&g) != 19 || h(&g) != 98; }
