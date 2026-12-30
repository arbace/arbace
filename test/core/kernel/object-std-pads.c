/* The padding C has zero in an automatic object's initializer with no option asking for more (gcc's -fzero-init-padding-bits=standard, the default): of
   each member and element left out, as a static's would be (C11 6.7.9p10, p19), and of the whole of an empty initializer's object (C23 6.7.11p11). The
   padding beside a member that is written has any value, and is not asked here (doc/core/SPEC.md §15.73).
   Judged against gcc's object of this file, linked with object-std-pads.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -std=gnu23 */
/* c2r-mutant: std-pad */
/* c2r-mutant: std-pad-over */
struct leaf { char tag; long body; };
struct tree { long root; struct leaf left; struct leaf more[2]; short last; };
struct nest { struct tree inner; int end; };
union pick { char one; long all; };
struct held { int n; union pick u; };
int holes(const void *object, unsigned long from, unsigned long to);
#define HOLE(p, m, last, next) holes(p, __builtin_offsetof(__typeof__(*(p)), m.last) + 1, __builtin_offsetof(__typeof__(*(p)), m.next))
int left_out(void) { struct tree t = { 1 }; return HOLE(&t, left, tag, body) + HOLE(&t, more[0], tag, body) + HOLE(&t, more[1], tag, body); }
int one_left(void) { struct tree t = { .left = { 2, 3 }, .more[1] = { 4, 5 }, .last = 6 }; return HOLE(&t, more[0], tag, body); }
int empty(void) { struct nest n = {}; return holes(&n, 0, sizeof n); }
int empty_inside(void) { struct tree t = { 1, {}, { [1] = { 7, 8 } } }; return HOLE(&t, left, tag, body) + HOLE(&t, more[0], tag, body); }
int nested(void) { struct nest n = { .inner.left.body = 9, .inner.left.tag = 1 }; return HOLE(&n, inner.more[0], tag, body) + HOLE(&n, inner.more[1], tag, body); }
int literal(void) { return ({ struct tree *t = &(struct tree){ .last = 1 }; HOLE(t, left, tag, body) + HOLE(t, more[1], tag, body); }); }
/* an empty list, then a designator into the same part: the padding of the part is the empty list's */
int written_over(void) { struct nest n = { {}, 3, .inner.left.tag = 1, .inner.left.body = 2, .inner.more[1].tag = 4, .inner.last = 5 }; return holes(&n, 0, 8) + HOLE(&n, inner.left, tag, body) + HOLE(&n, inner.more[1], tag, body); }
int array_over(int k) { struct leaf a[3] = { [1] = {}, [1].body = k, [1].tag = 1 }; return holes(a, sizeof *a + 1, sizeof *a + 8); }
int array(int k) { struct leaf a[4] = { [1] = { k, k } }; return holes(a, 1, 8) + holes(a, 2 * sizeof *a + 1, 2 * sizeof *a + 8) + holes(a, 3 * sizeof *a + 1, 3 * sizeof *a + 8); }
int in_union(void) { struct held h = { 5 }; return holes(&h, __builtin_offsetof(struct held, u), sizeof h) + ({ union pick e = {}; holes(&e, 0, sizeof e); }); }
int again(int times) { int n = 0; while (times-- > 0) { struct tree t = { times }; n += HOLE(&t, left, tag, body); __builtin_memset(&t, 0xa5, sizeof t); holes(&t, 0, 0); } return n; }
