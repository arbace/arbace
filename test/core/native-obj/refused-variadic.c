/* Our own writing. nobj-refused: no -mno-sse */
int first_of(int n, ...) { __builtin_va_list a; int r; __builtin_va_start(a, n); r = __builtin_va_arg(a, int); __builtin_va_end(a); return r; }
