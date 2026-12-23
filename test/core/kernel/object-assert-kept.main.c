/* object-assert-kept.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int later(void);
int stored(void);
int main(void) { printf("%d %d\n", later(), stored()); return 0; }
