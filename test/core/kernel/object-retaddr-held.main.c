/* object-retaddr-held.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void *asks(int);
int main(void) { printf("%d\n", asks(1) != 0); return 0; }
