/* object-bytes-across.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int left_out;
int new_front(int), high_front(int), at_corner(int), at_theirs(void *, int), at_next(void *, int);
void seen(void *p) { (void)p; }
int main(void)
{
	static short street[2][12];
	for (int n = 6; n < 19; n += 4) {
		printf("%d: %d ", n, new_front(n)); printf("%d ", at_corner(n)); printf("%d ", at_theirs(street[0], n)); printf("%d ", at_next(street[1], n));
		printf("%d, left out ", high_front(n)); printf("%d\n", left_out);
	}
	/* (the structure is 18 bytes; where nothing is known of the place no letter past it is tried) */
	printf("%d ", new_front(20)); printf("%d, left out ", at_corner(21)); printf("%d\n", left_out);
	return 0;
}
