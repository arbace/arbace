static int f(int *p) { return *p; }
extern int via_alias(int *) __attribute__((alias("f")));
int g(int *p) { return *p; }
extern int via_label(int *) __asm__("g");
static int u(int *p) __attribute__((used));
static int u(int *p) { return *p; }
int lab(int *p) __asm__("lab_real");
int lab(int *p) { return *p; }
__asm__(".globl zz\nzz: jmp lab_real\n");
extern int zz(int *);
int main(void) { int x = 1; return f(&x) + via_alias(&x) + g(&x) + via_label(&x) + u(&x) + lab(&x) + zz(&x) - 7; }
