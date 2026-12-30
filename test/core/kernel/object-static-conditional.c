/* statics whose initializers choose by a constant condition (doc/core/SPEC.md §15.39): an object's address or null, a function's or
   null, one conditional in another, a number, in an array; the arm not chosen names an object nothing defines. Judged against gcc's object of
   this file, linked with object-static-conditional.main.c. Arbace's own, EPL-1.0. */
/* c2r-no-undef: nowhere */
/* c2r-mutant: static-arm */
struct ops { int kind; int (*run)(void); };
extern const struct ops nowhere;
static int seven(void) { return 7; }
static const struct ops here = { 0 ? 4 : 3, sizeof(long) == 8 ? seven : (int (*)(void))0 };

struct space { long id; const struct ops *ops; };
struct space none = { .id = 5, .ops = (0 ? &nowhere : ((void *)0)) };
struct space some = { .id = 6, .ops = (1 ? &here : ((void *)0)) };
static const struct ops *all[] = { 1 ? (0 ? &nowhere : &here) : &nowhere, 0 ? &here : 0 };

const struct ops *ops_of(int i) { return i < 2 ? all[i] : i == 2 ? none.ops : some.ops; }
int run(void) { return some.ops->run() + here.kind; }
