/* Beside object-bytes-does.c: the blocks are as long as is asked for there. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long size;
struct week { short day[7]; };
const short calendar[12][31] = { { 1, 2, 3, 4 }, [3] = { [28] = 429, 430 }, [11] = { [24] = 1225, 1226, 1227, 1228, 1229, 1230, 1231 } };
unsigned days_wanted = 7;
void *fetch(size n) { short *p = calloc(1, n + 64); p[0] = n; return p; }
void copied(struct week *to, const struct week *from, size n) { memset(to, 0, sizeof *to); memcpy(to, from, n); }
void year_ends(size left, size n) { printf("%lu of %lu bytes left: ", left, n); }
void from_call(struct week *, size), from_typed_call(struct week *, size), from_number(struct week *), from_month(struct week *, unsigned, unsigned), from_year_end(struct week *, unsigned);
long in_builtin(size);
static struct week w;
static void show(void) { for (int k = 0; k < 7; k++) printf("%d ", w.day[k]); printf("\n"); }
int main(void)
{
	from_month(&w, 0, 1); show(); from_month(&w, 3, 27); show(); from_month(&w, 23, 24); show(); from_month(&w, 11, 27); show();
	from_year_end(&w, 7); show(); from_year_end(&w, 4); show();
	from_call(&w, 14); show(); from_typed_call(&w, 30); show(); from_number(&w); show();
	printf("%ld\n", in_builtin(8));
	return 0;
}
