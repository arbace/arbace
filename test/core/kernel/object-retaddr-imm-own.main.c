/* object-retaddr-imm-own.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void note(void *from) { }
void *seven(long *);
int main(void) { long n = 0; printf("%d %ld\n", seven(&n) != 0, n); return 0; }
