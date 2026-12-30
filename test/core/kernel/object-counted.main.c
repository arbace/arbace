/* object-counted.c's harness */
#include <stdio.h>
#include <string.h>
struct counted { short tag; unsigned nr; long v[]; };
struct plain { unsigned nr; long v[]; };
struct deep { signed char n; int k; int v[]; };
struct outer { int z; struct counted *in; };
extern int calls;
void set_counted(struct counted *, unsigned long), set_plain(struct plain *, unsigned long), set_deep(struct deep *, int), set_in(struct outer *, int), once(struct counted *, int);
int never(struct plain *), widths(struct counted *, struct deep *), types(const struct counted *, struct plain *);
unsigned grow(struct counted **);
static union { long all[4]; struct counted c; struct plain p; struct deep d; } u;
static void show(const char *n) { const unsigned char *b = (const void *)&u; int i; printf("%s", n); for (i = 0; i < 16; i++) printf(" %02x", b[i]); printf("\n"); }
int main(void) {
  struct counted *c = &u.c; struct outer o = { 1, c };
  memset(&u, 0x55, sizeof u); set_counted(c, 0x100000009ul); show("counted");
  memset(&u, 0x55, sizeof u); set_plain(&u.p, 9); show("plain");
  memset(&u, 0x55, sizeof u); set_deep(&u.d, 300); show("deep");
  memset(&u, 0x55, sizeof u); set_in(&o, 21); show("in");
  u.c.nr = 4; once(c, 3); printf("once %u %d\n", u.c.nr, calls);
  printf("never %d %d\n", never(&u.p), calls);
  printf("widths %d types %d grow %u\n", widths(c, &u.d), types(c, &u.p), grow(&c));
  return 0;
}
