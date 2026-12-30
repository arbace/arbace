/* object-statements-told.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long u64;
struct parcel { unsigned grams, inches; };
u64 plain(struct parcel p), light(struct parcel p), heavy(struct parcel p), tall(struct parcel p), wide(struct parcel p), both(struct parcel p);
int pull(void);

int main(void)
{
	struct parcel p = { 70000, 13 };
	printf("plain %lx light %lx heavy %lx\n", plain(p), light(p), heavy(p));
	printf("tall %lx wide %lx both %lx\n", tall(p), wide(p), both(p));
	printf("pull %d", pull());
	printf(" %d\n", pull());
	return 0;
}
