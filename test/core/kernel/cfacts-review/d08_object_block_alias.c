int x = 1;
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(const int *p) { extern __typeof__(x) z __asm__("x"); int s = *p; z = 7; return s * 10 + *p; }
int main(void) { extern int y __asm__("x"); return f(&x, &y) != 5 || g(&x) != 57; }
