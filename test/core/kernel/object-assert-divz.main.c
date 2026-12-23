/* object-assert-divz.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int divz(void);
int main(void) { printf("%d\n", divz()); return 0; }
