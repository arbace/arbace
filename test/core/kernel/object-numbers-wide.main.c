/* object-numbers-wide.c's harness: what each comparison gives, and what was told. Arbace's own. */
#include <stdio.h>
struct hold { unsigned long high : 40; long low : 40; long more : 50; };
static int told;
void cold(int n) { told += n; }
typedef int asks(struct hold *, int);
asks least, most, great, both, low, none, never, full, past, ones, round, alike, apart;
int main(void)
{
	static asks *const all[] = { least, most, great, both, low, none, never, full, past, ones, round, alike, apart };
	static struct hold rows[] = { { 0, 0, 0 }, { 5, 5, 5 }, { 0xffffffffff, -1, -1 }, { 0x8000000000, -0x8000000000, 0xffffffffff }, { 0x7fffffffff, 0x7fffffffff, -0x7fffffffff } };
	for (int i = 0; i < 13; i++) {
		printf("%d:", i);
		for (int k = 0; k < 5; k++) { told = 0; int r = all[i](rows + k, k); printf(" %d told %d", r, told); }
		printf("\n");
	}
	return 0;
}
