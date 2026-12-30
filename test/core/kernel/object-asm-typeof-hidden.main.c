/* object-asm-typeof-hidden.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
unsigned int hides(unsigned int);
int main(void) { printf("%u\n", hides(1)); return 0; }
