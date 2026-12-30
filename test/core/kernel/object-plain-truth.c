/* A truth value converted once, and the null pointer asked by name (doc/core/SPEC.md §15.48, rule 4); and where it stays: `!` of an order of
   floating values (a NaN's), a pointer against an address that is not null, a value of 2 as an int and as a _Bool.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-truth.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: plain-order */
/* c2r-mutant: null-any */
/* c2r-text: .is_null() */
/* c2r-no-text: null_mut::<node>() as usize */
/* c2r-no-text: !! */
/* c2r-no-text: null_mut::<u8>() as */
/* c2r-text: !(x < y) */
/* c2r-text: a != b */
#define NONE ((struct node *)0)
#define GONE ((struct node *)-1)
struct node { struct node *next; int v; };
static struct node third = { 0, 3 }, second = { &third, 2 }, lost;
struct node first = { &second, 1 };
int find(int v) {
  struct node *p = &first;
  while (p && !(p->v == v)) p = p->next;
  if (!p) return -1;
  if (p == NONE || NONE == p) return -2;
  return p->next != NONE ? p->next->v : !!p * 100;
}
int gone(int which) { lost.next = GONE; struct node *p = which ? lost.next : third.next; return (p == GONE) * 10 + (p != GONE) * 100 + (GONE == p ? 1 : 2) + (p == 0); }
int orders(double x, double y) { return !(x < y) + 10 * !(x >= y) + 100 * !(x == y) + 1000 * !(x != y); }
int twice(int a, int b) { int t = !!(a == b), u = !(a == b); _Bool w = a; if (!!w != 0) t += 10; if (!(!(a > b))) t += 100; if ((a > b) == 0) t += 1000; return t * 10 + u + (w == 1) * 5; }
int two(int a) { _Bool b = a; return b + (a == 1) + !!a * 10 + (!a == 0) * 100; }
unsigned long held(void *p, char *q) { return (p ? 1 : 2) + (q && *q ? 10 : 20) + ((p == (void *)q) ? 100 : 200) + (unsigned long)(p == (void *)0) * 1000; }
/* a null pointer of another type, cast; one of a pointer to an array and of a pointer to a pointer */
struct chain { struct chain *next; void *held; int (*rows)[4]; char **names; };
static struct chain last = { (void *)0, 0, 0, (void *)0 };
int casts(struct chain *c) {
  struct chain *none = (void *)0, own = { (void *)0, c, (void *)0, 0 };
  int (*rows)[4] = (void *)0;
  c->next = (struct chain *)(void *)0;
  c->names = (char **)(int *)0;
  return (none == c->next) + (own.next == last.next) * 2 + (rows == own.rows) * 4 + (own.held == c) * 8 + (c->names == last.names) * 16;
}
struct chain *next_of(struct chain *c) { return c ? c->next : (void *)0; }
