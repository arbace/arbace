/* object-assert-either.c's harness. Arbace's own. */
int printf(const char *, ...);
int either(int, int);
int main(void) { printf("%d\n", either(3, 4)); return 0; }
