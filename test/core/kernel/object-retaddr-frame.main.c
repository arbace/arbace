/* object-retaddr-frame.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void *frame(void);
int main(void) { printf("%d\n", frame() != 0); return 0; }
