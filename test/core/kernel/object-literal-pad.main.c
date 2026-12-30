#include <stdio.h>
#include <string.h>
struct key { char c; int i; short s; };
struct in { short s; struct key k; char end; };
struct two { struct key a, b; };
struct full { int a, b; };
extern struct key glob;
void given(struct key *, int), zero(struct key *), inner(struct in *), stepped(struct key **), member(struct two *, int), named(int), full(struct full *);
int chosen(int, struct key *);
static union { unsigned char b[64]; long align; } m;
static void *fresh(void) { memset(m.b, 0xaa, sizeof m); return m.b; }
static void show(const void *p, int n) { for (int i = 0; i < n; i++) printf("%02x", ((const unsigned char *) p)[i]); printf("\n"); }
int main(void) {
  given(fresh(), 5); show(m.b, 64);
  zero(fresh()); show(m.b, 64);
  inner(fresh()); show(m.b, 64);
  { struct key *p = fresh(); stepped(&p); printf("%d ", (int) (p - (struct key *) m.b)); show(m.b, 64); }
  member(fresh(), 1); show(m.b, 64);
  memset(&glob, 0xaa, sizeof glob); named(3); show(&glob, sizeof glob);
  printf("%d ", chosen(1, fresh())); show(m.b, 64);
  printf("%d ", chosen(0, fresh())); show(m.b, 64);
  full(fresh()); show(m.b, 64);
  return 0;
}
