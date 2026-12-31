/* object-sites-roots.c's harness. Arbace's own. */
int printf(const char *, ...);
int ask(void) { return 1; }
int near(int *), known(int *), far(int *, int);
int main(void) { int to[4] = {0}; printf("%d %d %d\n", near(to), known(to), far(to, 2)); return 0; }
