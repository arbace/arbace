/* object-assert-fails.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int fails(int);
int main(void) { printf("%d\n", fails(3)); return 0; }
