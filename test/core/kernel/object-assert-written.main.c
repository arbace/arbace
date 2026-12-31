/* object-assert-written.c's harness. Arbace's own. */
int printf(const char *, ...);
int written(int);
int main(void) { printf("%d\n", written(3)); return 0; }
