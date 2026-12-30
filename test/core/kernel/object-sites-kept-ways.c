/* A pointer with a size behind it that a function puts into memory in other ways than `p->m = v`, and reads back: in a structure's first value, copied, a literal, by memcpy, in an object of the
   file, an array's element, a block's static, a union, a local whose address goes on later. gcc 15.2 has the size, too little room each time, and refuses the unit. c2r doesn't read those ways: it
   says that it doesn't know (a row `lost` each) and refuses what hangs on it. Where no size is put there, or the member is volatile, there is none to know, and nothing is said. The mutant is silent
   (doc/core/SPEC.md §15.83). Arbace's own, EPL-1.0. */
/* c2r-refused: by_value: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_copy: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_literal: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_nested: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_memcpy: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_outer: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_row: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_static: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_union: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_shelf: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: lent_after: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-printed: put nothing another no_size restless */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-lost: by_value by_copy by_literal by_nested by_memcpy by_outer by_row by_static by_union by_shelf lent_after */
/* c2r-mutant: os-kept */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
union two { long *a; char *b; };
struct outer { int n; struct jar in; };
struct shelf { long *rows[4]; };
struct still { long *volatile notes; };
long *outer, *rows[8];
void by_value(struct jar *from) { struct jar o = { 1, box(1000), 0 }; put(o.notes, from->notes, 1024); }
void by_copy(struct jar *to, struct jar *from) { struct jar o = { 1, box(1000), 0 }; *to = o; put(to->notes, from->notes, 1024); }
void by_literal(struct jar *to, struct jar *from) { *to = (struct jar){ .more = 0, .notes = box(1000) }; put(to->notes, from->notes, 1024); }
void by_nested(struct outer *o, struct jar *from) { struct jar j = { 1, box(1000), 0 }; o->in = j; put(o->in.notes, from->notes, 1024); }
void by_memcpy(struct jar *to, struct jar *from) { struct jar o = { .notes = box(1000) }; __builtin_memcpy(to, &o, sizeof o); put(to->notes, from->notes, 1024); }
void by_outer(struct jar *from) { outer = box(1000); put(outer, from->notes, 1024); }
void by_row(struct jar *from, int i) { rows[i] = box(1000); put(rows[i], from->notes, 1024); }
void by_static(struct jar *from) { static long *w; w = box(1000); put(w, from->notes, 1024); }
void by_union(union two *u, struct jar *from) { u->b = box(1000); put(u->a, from->notes, 1024); }
void by_shelf(struct shelf *s, struct jar *from, int i) { s->rows[i] = box(1000); put(s->rows[i], from->notes, 1024); }
void lent_after(struct jar *from, void (*use)(long **)) { long *w = box(1000); put(w, from->notes, 1024); use(&w); }
void nothing(struct jar *to, struct jar *from) { put(to->notes, from->notes, 1024); }
void another(struct jar *to, struct jar *from) { to->more = box(1000); put(to->notes, from->notes, 1024); }
void no_size(struct jar *to, struct jar *from) { struct jar o = { 1, from->more, 0 }; *to = o; put(to->notes, from->notes, 1024); }
void restless(struct still *s, struct jar *from) { s->notes = box(1000); put(s->notes, from->notes, 1024); }
