/* K2's c2r, rungs V and U (arbace.kernel.c2r; SPEC §15.2, §15.3): raw pointers (*mut T, wrapping_add and wrapping_sub by
   the pointee, compared and subtracted as addresses), locals and arrays whose address escapes (&raw mut), #[repr(C)] structs
   copied, changed and reached through pointers, function pointers (Option<unsafe extern "C" fn>), a static mut counter and a
   block-scope static, a struct whose initializer names its own address (20020529-1: declared zero, then assigned); an update
   of a place with effects used as a value, its place once (990222-1), a chain of arrows (pr41750), a string literal indexed,
   a narrow one (pr90025) and a wide one (20010325-1), a function pointer cast to another prototype and compared with one
   (930608-1); each effect printed, the run judged against ci's. */
#include <stdio.h>

struct point { int x; int y; };
struct node { long v; struct node *next; short tag; };

static int counter;
static long table[4] = {10, 20, 30, 40};

static int next_id(void) { static int id = 100; return id++; }
static void bump(int *p, int by) { *p += by; }
static int sum(const int *a, int n) { int s = 0; while (n--) s += *a++; return s; }
static int twice(int x) { return 2 * x; }
static int neg(int x) { return -x; }
static int apply(int (*f)(int), int x) { return f ? f(x) : -1; }
static struct point mid(struct point a, struct point b) { struct point m = {(a.x + b.x) / 2, (a.y + b.y) / 2}; return m; }
static void shift(struct point *p, int d) { p->x += d; (*p).y -= d; }
static double halve(double d) { return d / 2; }
struct link { struct link *up; int v; };

/* a null pointer to an array, an argument (its type alone among the generic arguments lost the whole program) */
static int row(int (*p)[4]) { return p ? (*p)[1] : -1; }

int main(int argc, char **argv) {
  int a[6] = {1, 2, 3, 4, 5, 6}, x = 7, *p = a, *q = &a[5];
  long *lp = table;
  char s[8] = "pointer", *c = s;
  struct point u = {1, 2}, v, *pp = &v;
  struct node n2 = {2, 0, 9}, n1 = {1, &n2, 8}, self = {5, &self, 3};
  int (*ops[3])(int) = {twice, neg, 0};
  int i, t = 0;

  bump(&x, 5);
  printf("x %d argc %d\n", x, argc > 0);
  printf("p[2] %d *(p+3) %d q-p %ld q>p %d p==a %d\n", p[2], *(p + 3), (long) (q - p), q > p, p == a);
  i = *p++; printf("post %d now %d\n", i, *p);
  i = *++p; printf("pre %d now %d\n", i, *p);
  p--; printf("back %d\n", *p);
  lp += 2; printf("lp %ld diff %ld\n", *lp, (long) (lp - table));
  c += 3; *c = 'N'; printf("s %s c %c len %d\n", s, *c, (int) (c - s));
  printf("sum %d\n", sum(a, 6));
  v = u; v.x = 10; printf("u %d %d v %d %d\n", u.x, u.y, v.x, v.y);
  shift(pp, 3); printf("shift %d %d\n", pp->x, v.y);
  u = mid(u, v); printf("mid %d %d\n", u.x, u.y);
  for (struct node *n = &n1; n; n = n->next) t += n->v * n->tag;
  printf("nodes %d self %d %d\n", t, self.next == &self, (int) self.next->next->v);
  for (i = 0; i < 3; i++) printf("apply %d\n", apply(ops[i], 21));
  for (i = 0; i < 3; i++) { counter += i; printf("id %d\n", next_id()); }
  table[0] = counter;
  printf("counter %d table0 %ld\n", counter, table[0]);

  char month[5] = {31, 28, 31, 30, 31}, *mp = month + 5;
  int over = 0;
  while ((*--mp -= 28) > 0) over += *mp;
  i = 0; a[1] = 40; p = a;
  t = (p[++i] -= 3);
  t += (*p++ *= 2);
  printf("over %d from month %d: %d %d; i %d t %d a %d %d\n", over, (int) (mp - month), month[0], month[4], i, t, a[0], a[1]);
  struct link l0 = {0, 7}, l1 = {&l0, 8}, l2 = {&l1, 9}, *lp2 = &l2;
  lp2->up->up->v += 30;
  printf("chain %d %d\n", lp2->up->up->v, lp2->up->v);
  for (i = 0; i < 3; i++) printf("str %c %d\n", "xyz"[i], (int) L"ab\u00e9"[i]);
  double (*hp)() = (double (*)()) halve, (*hq)(double) = halve;
  printf("fnp %d %d %d\n", (void *) hp == (void *) hq, hq != 0, (double (*)(double)) hp == hq);
  int (*none)[4] = 0;
  printf("rows %d %d %d\n", row(0), row(&(int[4]){1, 2, 3, 4}), row(none));
  return argv[0] == 0;
}
