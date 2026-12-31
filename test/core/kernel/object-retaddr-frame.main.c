/* object-retaddr-frame.c's harness. Arbace's own. */
int printf(const char *, ...);
void *frame(void);
int main(void) { printf("%d\n", frame() != 0); return 0; }
