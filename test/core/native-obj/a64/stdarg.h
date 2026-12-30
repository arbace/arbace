/* Our own writing (knative-1226). */
typedef __builtin_va_list va_list;
#define va_start(l, n) __builtin_va_start(l, n)
#define va_arg(l, t) __builtin_va_arg(l, t)
#define va_copy(d, s) __builtin_va_copy(d, s)
#define va_end(l) __builtin_va_end(l)
