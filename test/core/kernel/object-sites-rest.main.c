/* object-sites-rest.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void met(void *p) { __builtin_memset(p, 'm', 32); }
int fill(void);
int main(void) { printf("%d\n", fill()); return 0; }
