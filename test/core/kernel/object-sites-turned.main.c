/* object-sites-turned.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int two(void), apart(int);
int main(void) { printf("%d %d\n", two(), apart(3)); return 0; }
