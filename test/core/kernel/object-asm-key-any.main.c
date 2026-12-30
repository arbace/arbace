/* The harness of object-asm-key-any.c: the loaves, each oven's count, and the ovens that the ledger's rows name. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern struct oven { short heat; int fired; } ovens[5];
struct slip { char oven; short loaves; };
struct row { int at, count; };
extern const struct row __start_ledger[], __stop_ledger[];
int morning(int), evening(const struct slip *, int), ordered(int, int);

int main(void)
{
	int named = 0;

	const struct slip slips[] = { { 1, 9 }, { 3, 8 }, { 2, 5 } };

	printf("%d %d %d\n", morning(6), evening(slips, 3), evening(slips + 1, 1));
	for (int i = 0; i < 5; i++) printf("%d ", ordered(i, 5));
	for (int i = 0; i < 5; i++) printf("%d ", ovens[i].fired);
	for (const struct row *r = __start_ledger; r < __stop_ledger; r++) {
		const char *count = (const char *)r + r->count, *at = (const char *)r + r->at;
		if (at[0] == (char)0x83 && at[1] == 0x05) named |= 1 << ((const struct oven *)(count - __builtin_offsetof(struct oven, fired)) - ovens);
	}
	printf("%x\n", named);
	return 0;
}
