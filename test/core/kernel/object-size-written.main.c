/* The other side of object-size-written.c. Arbace's own. */
int printf(const char *, ...);
int notch(int), groove(int);
int main(void) { for (int n = 0; n < 4; n++) printf("%d %d\n", notch(n), groove(n)); return 0; }
