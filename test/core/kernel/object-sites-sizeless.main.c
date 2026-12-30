/* object-sites-sizeless.c's harness. Arbace's own, EPL-1.0. */
typedef unsigned long size;
int printf(const char *, ...);
static char yard[32];
void met(void *p) { *(char *)p = 'm'; }
void *some(size n) { return n > 32 ? 0 : yard; }
int f1(void), f4(int);
int main(void) { printf("%d\n", f4(3)); return 0; }
