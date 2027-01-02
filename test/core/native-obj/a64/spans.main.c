/* Our own writing: spans.c's other side. */
#include <stdio.h>
struct pair { int a, b; }; struct bay { int from, to, kind; };
struct crate { char pads[40]; }; int heavy(struct crate c) { int s = 0; for (int i = 0; i < 40; i++) s = s * 3 + c.pads[i]; return s; }
int sixth(int), first(int), second(int), fourth(struct pair, struct bay); struct pair third(int), fifth(struct pair, int);
int width(struct pair p) { return p.b - p.a; } struct pair grow(struct pair p, int n) { p.b += n * 5; return p; }
void lent(const void *p, int n) { const unsigned char *b = p; for (int i = 0; i < n; i++) printf("%d ", b[i]); printf("\n"); }
int main(void) { printf("%d %d\n", first(5), second(4)); struct pair p = third(3); printf("%d %d\n", p.a, p.b); printf("%d\n", fourth(p, (struct bay){ 1, 2, 3 })); p = fifth(p, 6); printf("%d %d\n", p.a, p.b); printf("%d\n", sixth(5)); return 0; }
