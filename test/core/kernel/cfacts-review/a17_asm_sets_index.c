static int f(const int *p) { int i = 0; __asm__("movl $-1, %0" : "=r"(i)); int s = p[i]; i++; return s * 10 + p[i]; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 12; }
