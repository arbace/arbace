/* object-asm-typeof-local.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
unsigned long inside(unsigned long);
int main(void) { printf("%lu\n", inside(1)); return 0; }
