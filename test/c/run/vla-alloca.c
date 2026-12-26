/* ci-run verdict: exit 0. A block that declares a VLA and calls alloca gives neither's room back at its end, whichever came first (gcc's PR 65958: what
   alloca gives lives as long as the function), a block with a VLA alone does; and a VLA in a for's head lives as long as the loop.
   ci gave alloca's room back with the VLA's, and the head's before the loop began. An alloca that isn't evaluated (sizeof's operand, ..) is none.
   Checks itself. */
#include <stdio.h>

static int bad;
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }
static void fill(volatile char *p, int n, int with) { while (n--) *p++ = with; }

/* over whatever was given back */
#define COVER fill(__builtin_alloca(256), 256, 0)

static int after(int n) {
	char *kept = 0;
	if (n) { char row[n]; fill(row, n, 9); kept = __builtin_alloca(8); fill(kept, 8, 3); }
	COVER;
	return kept[0] + kept[7];
}
static int before(int n) {
	char *kept = 0;
	if (n) { kept = __builtin_alloca(8); char row[n]; fill(row, n, 9); fill(kept, 8, 4); }
	COVER;
	return kept[0] + kept[7];
}
static int within(int n) {
	char *kept = 0;
	if (n) { char row[n]; fill(row, n, 9); { kept = __builtin_alloca(8); fill(kept, 8, 5); } }
	COVER;
	return kept[0] + kept[7];
}
static int around(int n) {
	char *kept[4];
	int sum = 0;
	for (int i = 0; i < 4; i++) { char row[n + i]; fill(row, n + i, 9); kept[i] = __builtin_alloca(8); fill(kept[i], 8, i + 1); if (i == 1) continue; }
	COVER;
	for (int i = 0; i < 4; i++) sum = sum * 10 + kept[i][7];
	return sum;
}
static int head(int n) {
	int sum = 0;
	for (char seen[n], i = 0; i < n; i++) {
		char row[n];
		fill(row, n, 100);
		seen[i] = i;
		if (i == n - 1) for (int k = 0; k < n; k++) sum += seen[k];
	}
	return sum;
}
static int head_and_alloca(int n) {
	char *kept = 0;
	for (char seen[n], i = 0; i < n; i++) { seen[i] = 6; if (!kept) kept = __builtin_alloca(8), fill(kept, 8, 0); kept[7] += seen[i]; }
	COVER;
	return kept[7];
}
/* no alloca: a gigabyte in all, a few pages at a time */
static int again(int n) {
	int sum = 0;
	for (int i = 0; i < 20000; i++) { char row[n]; row[i % n] = 1; sum += *(volatile char *)&row[i % n]; }
	return sum;
}

/* no alloca called either, but in the last: the size of an array is asked for */
static int unasked(int n) {
	int sum = 0;
	for (int i = 0; i < 20000; i++) {
		volatile char row[n];
		typeof(__builtin_alloca(4)) at = 0;
		row[i % n] = sizeof(__builtin_alloca(3)) == sizeof(void *);
		sum += row[i % n] + _Generic(__builtin_alloca(5), void *: 1, default: 0) + (at != 0);
		(void)_Alignof(__builtin_alloca(6)), (void)__builtin_constant_p(__builtin_alloca(7));
	}
	return sum;
}
static int asked(int n) {
	char *kept = 0;
	int size = 0;
	if (n) { char row[n]; fill(row, n, 9); size = sizeof(char[(kept = __builtin_alloca(8), fill(kept, 8, 7), n)]); }
	COVER;
	return kept[0] + kept[7] + size;
}

int main(void)
{
	want("alloca after the VLA", after(5), 6);
	want("alloca before the VLA", before(5), 8);
	want("alloca in a block within", within(5), 10);
	want("each time around", around(5), 1234);
	want("a VLA in a for's head", head(9), 36);
	want("alloca in that loop", head_and_alloca(9), 54);
	want("a VLA alone", again(50000), 20000);
	want("alloca not evaluated", unasked(50000), 40000);
	want("alloca for a size", asked(5), 19);
	return bad;
}
