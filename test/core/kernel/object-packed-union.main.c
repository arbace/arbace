#include <stdio.h>
#include <string.h>
#define TIGHT __attribute__((packed))
typedef unsigned long long wide;
union coin { short face; unsigned char side[2]; } TIGHT;
union purse { wide sum; int part[2]; union coin small; struct { char kind; short weight; } note; } TIGHT;
struct pocket { char seam; union purse left; union { unsigned hash; unsigned char dust[7]; } TIGHT; union coin row[3]; short end; };
struct shelf;
int sizes(void), offsets(void); wide sum(union purse *), local(int); void set(union purse *, wide), swap(union purse *, union purse *);
int step(struct pocket *, int), late(struct pocket *), walk(struct pocket *), seen(volatile struct pocket *); long where(struct pocket *);
void copy(struct pocket *, const struct pocket *); struct pocket *mine(void); double half(struct shelf *, double); wide mixed(struct shelf *, wide);
static unsigned char a[64] __attribute__((aligned(16))), b[64] __attribute__((aligned(16)));
static void show(const char *what, const unsigned char *p, int n) { printf("%s", what); while (n--) printf(" %02x", *p++); printf("\n"); }
int main(void) {
  printf("sizes %d offsets %d local %llx\n", sizes(), offsets(), local(-300));
  struct pocket *m = mine(); printf("mine %d %d %x %d %d\n", m->seam, m->left.part[1], m->hash, m->row[1].face, m->end);
  for (int at = 0; at < 8; at++) {   /* a union anywhere */
    for (int i = 0; i < 64; i++) { a[i] = i * 7 + at; b[i] = i * 5 + 1; }
    union purse *p = (void *)(a + at), *q = (void *)(b + 7 - at);
    printf("at %d: %llx", at, sum(p)); set(p, 0x1122334455667788ull + at); swap(p, q); printf(" %llx %llx\n", sum(p), sum(q));
  }
  for (int at = 0; at < 8; at += 2) { /* the structures, aligned to 2 by their own members */
    for (int i = 0; i < 64; i++) { a[i] = i * 7 + at; b[i] = i * 5 + 1; }
    struct pocket *p = (void *)(a + at), *q = (void *)(b + at);
    printf("step %d %d walk %d where %ld seen %d late %d\n", step(p, 1), step(p, 2), walk(p), where(p), seen(p), late(p));
    copy(q, p); show("a", a, 34); show("b", b, 34);
  }
  for (int at = 0; at < 16; at += 4) { memset(a, 0, 64); struct shelf *s = (void *)(a + at); printf("half %g %g mixed %llu\n", half(s, 1.5), half(s, 0.25), mixed(s, 1000 + at)); show("s", a, 40); }
  return 0;
}
