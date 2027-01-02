/* The second argument of the size builtins as another type than int (doc/core/SPEC.md §15.56): C makes it an int first, so 1.0 asks what 1 asks, the 39 bytes behind `row + 1`; read as it is
   written it was no number and the answer 0. Refused by name.
   Judged with object-size-type.main.c. Arbace's own. */
/* c2r-refused: whose second argument is no number from 0 to 3 before it is an int */
/* c2r-mutant: objsize-type */
static char row[40];
unsigned long left(void) { return __builtin_object_size(row + 1, 1.0); }
