/* The addresses a function of variable arguments isn't given (doc/core/SPEC.md §15.36), refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: framed: the frame's address in a variadic function: c2r's entry has another frame than gcc's */
/* c2r-refused: further: __builtin_return_address of a level that is not the constant 0: no caller's frame is known */
/* c2r-refused: crowded: the return address of crowded, a variadic function: its named arguments leave no two registers */
/* c2r-refused: heavy: the return address of heavy, a variadic function: a named argument on the stack */
/* c2r-refused: parted: the return address in a variadic function that never starts its list and that no other unit calls: gcc may inline it, and whose it is it decides */
/* c2r-printed: asks */
typedef __builtin_va_list list;
struct quad { long v[4]; };
void *framed(int n, ...) { return __builtin_frame_address(0); }
void *further(int n, ...) { return __builtin_return_address(1); }
int crowded(int a, int b, int c, int d, int e, ...) { list l; int v; __builtin_va_start(l, e); v = __builtin_va_arg(l, int); __builtin_va_end(l); return __builtin_return_address(0) ? v : 0; }
int heavy(struct quad q, ...) { list l; int v; __builtin_va_start(l, q); v = __builtin_va_arg(l, int); __builtin_va_end(l); return __builtin_return_address(0) ? v : 0; }
/* gcc makes such a one a part of its caller, as any */
static inline void *parted(int n, ...) { return __builtin_return_address(0); }
void *asks(void) { return parted(1, 2); }
