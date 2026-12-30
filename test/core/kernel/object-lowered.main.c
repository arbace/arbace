#include <stdio.h>
#include <string.h>
typedef long sum_even __attribute__((aligned(2)));
struct span { long from, to; };
typedef struct span span_even __attribute__((aligned(2)));
struct line { short kind; sum_even sum; };
long sum_at(sum_even *); void set_sum(sum_even *, long); long sum_once(sum_even *); long after(const char *, int);
long doubled(struct line *); long ends(span_even *); long whole(long *); int place(sum_even *);
int main(void)
{
	static _Alignas(16) char page[64];
	struct line l = { 5, 21 };
	long own = 9;
	memcpy(page, "abcdef", 6);
	set_sum((sum_even *) (page + 6), 0x1122334455667788);
	printf("%lx %lx %lx\n", sum_at((sum_even *) (page + 6)), sum_once((sum_even *) (page + 6)), after(page, 6));
	set_sum((sum_even *) (page + 14), -3);
	printf("%ld %d %d\n", ends((span_even *) (page + 6)), place((sum_even *) (page + 14)), place(&own));
	printf("%ld %ld %ld %s\n", doubled(&l), l.sum, whole(&own), page[5] == 'f' ? "text kept" : "text lost");
	return 0;
}
