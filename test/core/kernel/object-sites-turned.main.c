/* object-sites-turned.c's harness. Arbace's own. */
int printf(const char *, ...);
int two(void), apart(int);
int main(void) { printf("%d %d\n", two(), apart(3)); return 0; }
