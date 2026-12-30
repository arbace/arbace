/* object-entropy.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int all(int);
int main(void) { printf("%d\n", all(4)); printf("%d\n", all(3)); return 0; }
