// rv-refs-go (review of refs-go-1222 step 1, finding M3): an object read beside a call that writes it through a printed parameter,
// in the caller and in a callee; a null passed on; a struct holding a union. With CGO_REFS=1 at 0666bc742a its run is ci's:
// "13 34 17", "24 24 17 17", "69 31031", "38 -1", "42". The mutants that drop the binding of such reads (cgo.ae's ref-target
// :shared, the ref-addressed local's :shared and :mem?) print 76 for 69, or "20 34 17"; cgo-refs-struct.c passes them. Not in any list yet.
#include <stdio.h>
struct box { int lo, hi, tag; };
struct u { int k; union { int i; float f; } v; };
static int bump(struct box *b) { b->tag += 7; return b->tag; }
static int both(struct box *b) { return b->tag + bump(b); }
static int both2(struct box *b) { return bump(b) * 1000 + b->tag; }
static int getk(const struct u *p) { return p->k + p->v.i; }
static int tag0(const struct box *b) { return b->tag; }
static int tagged(const struct box *b) { return b ? tag0(b) : -1; }
int main(void) {
  struct box b = {1, 2, 3};
  int t = b.tag + bump(&b);
  int t2 = bump(&b) + b.tag;
  printf("%d %d %d\n", t, t2, b.tag);
  printf("%d %d %d %d\n", b.tag, bump(&b), b.tag, tagged(&b));
  printf("%d %d\n", both(&b), both2(&b));
  printf("%d %d\n", tagged(&b), tagged(NULL));
  struct u x = {1, {.i = 41}};
  printf("%d\n", getk(&x));
  return 0;
}
