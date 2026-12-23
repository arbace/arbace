int g = 1;
static int f(const int *p) { int s = *p; __asm__ volatile ("movl $9, g(%%rip)" ::: "memory"); return s * 10 + *p; }
int main(void) { return f(&g) != 19; }
