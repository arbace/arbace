/* A member of a union that is only asked about (doc/core/SPEC.md §15.67): __builtin_constant_p and __builtin_object_size read nothing, and
   their answer stands in the text without the member. c2r took the C side's reading of it for a read in a safe function, and stopped at the
   whole unit. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-union-asked.main.c. Arbace's
   own, EPL-1.0. */
/* c2r-mutant: union-asked */
union word { int whole; char part[8]; struct { short low, high; } half; };
union word shared;
int known(union word w) { return __builtin_constant_p(w.whole) ? 1 : 2; }
int inner(union word w) { return __builtin_constant_p(w.half.high) ? 3 : 4; }
unsigned long room(void) { return __builtin_object_size(shared.part, 1) + 100 * __builtin_object_size(&shared.part[3], 1); }
/* one that is read, beside: the function is no safe one */
int both(union word w) { return __builtin_constant_p(w.whole) ? 5 : w.half.low; }
