// c-va-align-cx-1224: a union of a vector and a long is an integer eightbyte and an SSE one, two registers: after one long at the
// next multiple of 16 under ci, as abi-va-registers-odd is; it had been refused
#include <stdarg.h>
#include <stdio.h>
typedef long v2l __attribute__((vector_size(16)));
union U { v2l a; long b[2]; long c; };
static long f(int n, ...) { va_list ap; va_start(ap, n); long a = va_arg(ap, long); U u = va_arg(ap, U); long b = va_arg(ap, long); va_end(ap); return ((a * 10 + u.b[0]) * 10 + u.b[1]) * 10 + b; }
int main() { U u; u.b[0] = 3; u.b[1] = 4; printf("%ld\n", f(0, 1L, u, 2L)); return 0; }
