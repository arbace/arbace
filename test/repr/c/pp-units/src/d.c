/* a unit of its own for reprint --units: read beside c.c in one process, its directives kept */
#include <deep.h>
#define TWICE(x) ((x) + (x))
#if DEEP
static int d(int a) { return TWICE(a) + DEEP; }
#else
#error "no header"
#endif
struct deep *e(void) { return (struct deep *) 0; }
int (*const f)(int) = &d;
