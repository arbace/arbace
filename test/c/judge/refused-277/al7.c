int x = 5;
int *px = &x;
extern int *__attribute__((alias("px"))) p;
static int g(void) { return 7; }
int (__attribute__((alias("g"))) f(void));
int main(void) { return f() != 7; }
