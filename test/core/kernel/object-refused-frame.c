/* What c2r refuses by name of a function's frame and return address, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: __builtin_return_address in a nested function */
/* c2r-refused: the return address of a nested function, or of the function it is inlined into */
/* c2r-refused: the return address in an inline function that calls itself */
/* c2r-refused: __builtin_return_address of a level that is not the constant 0 */
/* c2r-refused: __builtin_frame_address of a level that is not the constant 0 */
/* c2r-refused: __builtin_apply_args */
/* c2r-refused: setjmp */
extern int setjmp(void *) __attribute__((__returns_twice__));
int around(int x) { int inner(void) { return (__builtin_return_address(0) != 0) + x; } return inner(); }
static inline void *again(int n) { return n ? again(n - 1) : __builtin_return_address(0); }
void *level(void) { return __builtin_return_address(1); }
void *frame(void) { return __builtin_frame_address(1); }
void *arguments(void) { return __builtin_apply_args(); }
int twice(void *b) { return setjmp(b) ? 1 : (again(3) != 0); }
