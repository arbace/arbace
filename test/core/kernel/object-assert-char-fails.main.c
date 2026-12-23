/* object-assert-char-fails.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int c200(int);
int main(void) { printf("%d\n", c200(3)); return 0; }
