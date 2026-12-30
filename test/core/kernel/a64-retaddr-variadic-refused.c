/* The addresses a function of variable arguments isn't given (doc/core/SPEC.md §15.36), each by name. Arbace's own, EPL-1.0. */
/* c2r-refuses: framed the frame's address in a variadic function */
/* c2r-refuses: further __builtin_return_address of a level */
/* c2r-refuses: crowded its named arguments leave no two registers */
/* c2r-refuses: parted a variadic function that never starts its list */
/* c2r-printed: fits asks */
typedef __builtin_va_list list;
void *framed(int n, ...) { return __builtin_frame_address(0); }
void *further(int n, ...) { return __builtin_return_address(1); }
int crowded(int a, int b, int c, int d, int e, int f, int g, ...) { list l; int v; __builtin_va_start(l, g); v = __builtin_va_arg(l, int); __builtin_va_end(l); return __builtin_return_address(0) ? v : 0; }
int fits(int a, int b, int c, int d, int e, int f, ...) { list l; int v; __builtin_va_start(l, f); v = __builtin_va_arg(l, int); __builtin_va_end(l); return __builtin_return_address(0) ? v : 0; }
/* gcc makes such a one a part of its caller, as any */
static inline void *parted(int n, ...) { return __builtin_return_address(0); }
void *asks(void) { return parted(1, 2); }
