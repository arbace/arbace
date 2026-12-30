/* An inline function that asks for the size behind a pointer in an object, or behind an element of a table, that its caller names: gcc 15.2 has the first value's once it inlines, where the object
   stands (object-sites-first.c). A size that no parameter can carry is asked of the function alone, and c2r says that gcc may know it (a row `lost` of each such function), but not of one whose
   calls name nothing that stands. The mutant is silent. The assertions, read call by call, have the number, enough here (doc/core/SPEC.md §15.83). Arbace's own, EPL-1.0. */
/* c2r-lost: put_in put_at */
/* c2r-mutant: os-first-handed */
/* c2r-no-undef: short_of_room */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void fill(void *to, const void *from, size n);
struct jar { int id; long *notes; };
#define ALWAYS static inline __attribute__((__always_inline__))
#define PUT(to, from, n) do { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < (n)) short_of_room(); fill(to, from, n); } while (0)
static long few[8];
static const struct jar fixed = { 1, few };
static long *const row[] = { few, few + 4 };
ALWAYS void put_in(const struct jar *j, const long *from, size n) { PUT(j->notes, from, n); }
ALWAYS void put_at(int i, const long *from, size n) { PUT(row[i], from, n); }
ALWAYS void put_on(const struct jar *j, const long *from, size n) { PUT(j->notes, from, n); }
void f(const long *from) { put_in(&fixed, from, 32); }
void g(const long *from) { put_at(1, from, 32); }
void h(const struct jar *j, const long *from) { put_on(j, from, 128); }
