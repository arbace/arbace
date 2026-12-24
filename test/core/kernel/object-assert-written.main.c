/* object-assert-written.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int written(int);
int main(void) { printf("%d\n", written(3)); return 0; }
