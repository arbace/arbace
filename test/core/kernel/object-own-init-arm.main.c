/* object-own-init-arm.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int either(int);
int main(void) { printf("%d %d\n", either(2), either(5)); return 0; }
