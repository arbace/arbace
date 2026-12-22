// cgo's reference rungs, step 1 (doc/core/SPEC.md §15.7.1, refs-go-1222): a pointer parameter to a structure, :ref or :ref-mut
// in cfacts' answer, printed as Go's *T of the Go struct, the object a Go variable; with :null a pointer that may be nil. Each
// parameter's answer (core.cfacts' form) beside it; the functions printed with Go pointers are named in cgo-refs.edn.
#include <stdio.h>
#include <stdlib.h>

struct pt { int x, y; };
struct box { struct pt lo, hi; int tag; };

static int area(const struct box *b) { return (b->hi.x - b->lo.x) * (b->hi.y - b->lo.y); }      //: area.b ref
static void grow(struct box *b, int d) {                                                          //: grow.b ref-mut
  b->lo.x -= d; b->lo.y -= d; b->hi.x += d; b->hi.y += d; b->tag++;
}
static int norm1(const struct pt *p) { return abs(p->x) + abs(p->y); }                           //: norm1.p ref
static int span(const struct box *b) { return norm1(&b->lo) + norm1(&b->hi); }                   //: span.b ref
static void twice(struct box *b) { grow(b, 1); grow(b, 2); }                                     //: twice.b ref-mut
static int tagged(const struct box *b) { return b ? b->tag : -1; }                               //: tagged.b ref null
static struct box whole(const struct box *b) { struct box c = *b; c.tag = 100 + b->tag; return c; }  //: whole.b ref

// the object's address also kept elsewhere: Go's pointer needs the object a Go variable, so the parameter is declined (P1)
static const struct pt *kept;
static void keep(const struct pt *p) { kept = p; }                                               //: keep.p - stored
static int peek(const struct pt *p) { return p->x * 10 + p->y; }                                //: peek.p ref borrow address-kept
// its address taken: the signature stays
static int perim(const struct box *b) { return 2 * ((b->hi.x - b->lo.x) + (b->hi.y - b->lo.y)); }  //: perim.b - address-taken

int main(void) {
  struct box b = {{1, 2}, {4, 6}, 0};
  struct box bs[3] = {{{0, 0}, {1, 1}, 1}, {{-2, -2}, {2, 3}, 2}, {{-5, 1}, {0, 7}, 3}};
  struct pt q = {-3, 4}, r = {7, -8}, s = {2, 9};
  struct box d = {{0, 0}, {3, 5}, 9};
  int (*fp)(const struct box *) = perim;
  printf("area %d span %d\n", area(&b), span(&b));
  grow(&b, 1);
  twice(&b);
  printf("grown %d %d %d %d tag %d area %d\n", b.lo.x, b.lo.y, b.hi.x, b.hi.y, b.tag, area(&b));
  for (int i = 0; i < 3; i++) printf("bs[%d] area %d\n", i, area(&bs[i]));
  printf("span %d\n", span(&bs[2]));
  printf("tagged %d %d %d\n", tagged(&b), tagged(&bs[2]), tagged(NULL));
  struct box c = whole(&bs[1]);
  printf("whole tag %d area %d\n", c.tag, area(&c));
  printf("norm1 %d %d\n", norm1(&q), norm1(&bs[2].hi));
  keep(&r);
  printf("peek %d %d %d perim %d %d\n", peek(&r), peek(&s), kept->x, fp(&d), area(&b));
  return 0;
}
