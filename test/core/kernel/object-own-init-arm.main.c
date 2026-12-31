/* object-own-init-arm.c's harness. Arbace's own. */
int printf(const char *, ...);
int either(int);
int main(void) { printf("%d %d\n", either(2), either(5)); return 0; }
