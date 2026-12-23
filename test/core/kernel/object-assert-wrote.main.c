/* object-assert-wrote.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int winc(int);
int main(void) { printf("%d\n", winc(3)); return 0; }
