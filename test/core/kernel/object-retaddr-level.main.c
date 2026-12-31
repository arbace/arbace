/* object-retaddr-level.c's harness. Arbace's own. */
int printf(const char *, ...);
void *above(void);
int main(void) { printf("%d\n", above() != 0); return 0; }
