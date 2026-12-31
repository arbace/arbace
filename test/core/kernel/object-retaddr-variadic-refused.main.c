/* object-retaddr-variadic-refused.c's harness. Arbace's own. */
int printf(const char *, ...);
void *asks(void);
int main(void) { printf("%d\n", asks() != 0); return 0; }
