/* GNU's `copy` on a type (doc/core/SPEC.md §15.53): the other type's `packed` and `aligned` come with it, which the checker does not read:
   refused by name. Printed, the structure has the plain layout. Judged by core-kernel c2r-objects-judge against gcc's object of this
   file, linked with object-copy-type.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: the attribute copy on a type or an object, which c2r does not print */
/* c2r-mutant: noted */
struct __attribute__((packed)) tight { char tag; int size; };
struct __attribute__((copy((struct tight *)0))) record { char tag; int size; };
int size_of(const struct record *r) { return r->size; }
unsigned long bytes(void) { return sizeof(struct record); }
