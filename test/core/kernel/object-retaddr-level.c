/* The return address (doc/core/SPEC.md §15.36): of a level above 0, a caller's caller's, refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: above: __builtin_return_address of a level that is not the constant 0 */
void *above(void) { return __builtin_return_address(1); }
