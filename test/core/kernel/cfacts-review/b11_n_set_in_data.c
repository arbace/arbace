static int f(const int *p, int n) { int s = 0; __asm__("addl $2, %0" : "+r"(n)); for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int g(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { __asm__("addl $1, %0" : "+r"(i)); s = s * 10 + p[i]; } return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 2) != 1234 || g(a, 3) != 24; }
