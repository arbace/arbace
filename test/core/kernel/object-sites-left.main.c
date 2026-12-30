/* object-sites-left.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int ask(int n) { return n; }
int small(void);
int main(void) { printf("%d\n", small()); return 0; }
