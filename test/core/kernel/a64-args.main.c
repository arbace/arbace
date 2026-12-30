/* a64-args.c's harness (core-kernel c2r-objects-a64 --gcc). Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
void note (int k) { putchar (k < 10 ? '0' + k : k); }
void got (long a, long b, long c) { printf (" (%ld %ld %ld)", a, b, c); }
int vari (const char *f, ...) { (void) f; return 0; }
int count (const char *f, ...) { va_list l; va_start (l, f); int a = va_arg (l, int); long b = va_arg (l, long), c = va_arg (l, long); int d = va_arg (l, int); long e = va_arg (l, long); va_end (l); printf (" (%d %ld %ld %d %ld)", a, b, c, d, e); return 0; }
extern void row0 (void), row1 (void), row2 (void), row3 (void), row4 (void), row5 (void), row6 (void), row7 (void), row8 (void), row9 (void), row10 (void), row11 (void), row12 (void), row13 (void), row14 (void), row15 (void), row16 (void), row17 (void), row18 (void), row19 (void), row20 (void);
int main (void)
{
	void (*const rows[]) (void) = { row0, row1, row2, row3, row4, row5, row6, row7, row8, row9, row10, row11, row12, row13, row14, row15, row16, row17, row18, row19, row20 };
	for (unsigned i = 0; i < sizeof rows / sizeof *rows; i++) { printf ("%u: ", i); rows[i] (); putchar ('\n'); }
	return 0;
}
