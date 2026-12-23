static int g = 1;
static int f(const int *p) { int s = *p; { extern void set(void); set(); } return s * 10 + *p; }
__asm__(".text\n.globl set\nset: movl $9, g(%rip)\n ret\n");
int main(void) { return f(&g) != 19; }
