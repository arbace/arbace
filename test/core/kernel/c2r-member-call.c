/* Item 481's last commit (main's fault, beside the re-check's finding 1): a member of a member of a returned struct
   (`return mk(a).p.x;`, main's program at da5678160 as nest, mknest and usemk: a typedef'd member, an unnamed struct's
   member, a bit-field), a value's member's member read, and an element of a value's array member (`mk(a).q[1].y`). Before,
   the first printed a place as a value, which repr-rust's printer refused ("an expression form: nil", the program lost),
   and the second was not yet ("an index of no array or pointer"). Controls rvalue-member, rvalue-index (each the old
   path), nil-form (a nil in every body: refused by name, c2r-shape, not thrown).
   c2r-run: equal */
#include <stdio.h>

struct in { int x, y; double d; };
struct out { int k; struct in p; struct in q[2]; };

static struct out mk(int a) {
  struct out o = { a, { a * 2, a * 3, a * 0.5 }, { { a + 1, a + 2, 1.5 }, { a + 3, a + 4, 2.5 } } };
  return o;
}
typedef struct pt { int x, y; } pt;
struct nest { pt p; struct { short k; } in; unsigned f : 5; };
struct nest mknest(int a) { struct nest n = { { a, 2 }, { 3 }, 1 }; return n; }
int usemk(int a) { return mknest(a).p.x; }
static int usein(int a) { return mknest(a).in.k + mknest(a).f; }

static int get(int a) { return mk(a).p.x; }
static int gety(int a) { return mk(a).p.y + mk(a).k; }
static double getd(int a) { return mk(a).p.d * 2; }
static int getq(int a) { return mk(a).q[1].y; }

int main(void) {
  int z = mk(2).p.y;
  printf("get %d gety %d getd %g getq %d z %d\n", get(5), gety(7), getd(3), getq(4), z);
  printf("inline %d %d\n", mk(9).p.x + 1, mk(10).q[0].x);
  printf("nest %d %d\n", usemk(5), usein(6));
  return 0;
}
