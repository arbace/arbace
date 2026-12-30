/* A call through a pointer whose function gives a long double (doc/core/SPEC.md §15.65): x87's register, which no Rust type names, and the
   pointer is another unit's to choose. Refused by name, as the function itself is. Arbace's own, EPL-1.0. */
/* c2r-refused: a long double or complex value to or from a function called through a pointer */
/* c2r-mutant: wide-pointer */
/* c2r-mutant-refused: a call through a pointer, a long double by value that gcc passes as x87's */
int through(long double (*half)(int), int n) { return (int)half(n); }
