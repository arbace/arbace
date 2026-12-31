/* object-retaddr-held.c's harness. Arbace's own. */
int printf(const char *, ...);
void *asks(int);
int main(void) { printf("%d\n", asks(1) != 0); return 0; }
