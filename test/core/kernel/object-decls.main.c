/* object-decls.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct nolock {};
struct part { int a; struct nolock lock; unsigned on : 1; unsigned level : 3; int b; };
struct row { const char *name; int n; };
extern const struct row rows[];
extern const char digits[];
extern int *const hidden_at;
int rows_sum(int);
int even(int);
int hidden_next(void);
int part_sum(struct part *);
int count_digits(const char *);

struct handle;
struct ops { int (*open)(struct handle *); int (*id)(int); };
int call_id(const struct ops *, int);
static int twice(int v) { return 2 * v; }

int main(void) {
  struct ops o = { 0, twice };
  struct part p = { 3, {}, 0, 0, 4 };
  printf("%d %s %s\n", rows_sum(3), rows[2].name, digits);
  printf("%d %d\n", even(4), even(7));
  *hidden_at += 100;
  printf("%d\n", hidden_next());
  printf("%d %u %u\n", part_sum(&p), p.on, p.level);
  printf("%d\n", count_digits("a1b22c/:9"));
  printf("%d\n", call_id(&o, 21));
  return 0;
}
