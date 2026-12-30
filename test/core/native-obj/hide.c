/* Our own writing (knative-1226): a unit whose every name the pragma it begins with hides, but the one that says otherwise.
 * nobj-hidden: theirs
 * nobj-hidden: help
 * nobj-no-undef: __builtin_unreachable
 * nobj-mutant: hidden-none
 */
/* (their lines laid out as a preprocessor of another make may) */
struct point
{
int x, y;
}
;
typedef struct { int x; }
other; __attribute__((unused)) static inline
int twice(int a)
{ return a + a; }
#pragma GCC visibility push(hidden)
extern int theirs; int help(int); extern __attribute__((visibility("default"))) int open_one;
int mine = 4;
int inside(struct point *p) { return twice(p->x) + help(p->y) + theirs + mine; }
int plain(int k) { if (k > 1000) __builtin_unreachable(); return k + open_one; }
