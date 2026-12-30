#include <stdio.h>
#include <string.h>
struct wheel { char *near, *far; int teeth; };
int spun(struct wheel *);
int slid(struct wheel *, int);
void fill(void *p) { memset(p, 7, 12); }
void beyond(void) { puts("beyond"); }
int main(void) { char a[4] = "ab", b[4] = "cd"; struct wheel w = { a, b, 1 }; printf("%d %d\n", spun(&w), w.far == a); printf("%d %d %d\n", slid(&w, 0), slid(&w, 1), slid(&w, 2)); return 0; }
