/* object-assert-either.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int either(int, int);
int main(void) { printf("%d\n", either(3, 4)); return 0; }
