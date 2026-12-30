/* object-of-none.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int members(int), past(int);
int main(void) { printf("%d %d\n", members(3), past(0)); return 0; }
