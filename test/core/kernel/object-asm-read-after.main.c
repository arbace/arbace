#include <stdio.h>
typedef unsigned long u64;
u64 local(u64), param(u64), member(u64), element(u64), cast(u64), literal(u64), two(u64);
u64 by_line(u64), by_semi(u64), by_back(u64), by_macro(u64), by_name(u64), by_param(u64), read_first(u64);
int main(void)
{
	for (u64 i = 0; i < 4; i++) {
		u64 v = i * 7 + 1;
		printf("%lu %lu %lu %lu %lu %lu %lu\n", local(v), param(v), member(v), element(v), cast(v), literal(v), two(v));
		printf("%lu %lu %lu %lu %lu %lu %lu\n", by_line(v), by_semi(v), by_back(v), by_macro(v), by_name(v), by_param(v), read_first(v));
	}
	return 0;
}
