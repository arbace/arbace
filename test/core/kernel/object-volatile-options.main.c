/* object-volatile-options.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct twins { unsigned left, right; };
struct mixed { int wide; short narrow; };
struct nested { struct twins only; };
struct halves { unsigned short left, right; };
struct bytes { unsigned char left, right; };
struct three { unsigned x, y, z; };
struct six { unsigned short x, y, z; };
union either { unsigned char tag; struct twins both; };
union small { unsigned short word; struct bytes both; };
#define STORES(K, T) void given_##T(volatile K T *, K T); void loaded_##T(volatile K T *, const K T *);
STORES(struct, twins) STORES(struct, mixed) STORES(struct, nested) STORES(struct, halves) STORES(struct, bytes) STORES(struct, three) STORES(union, either) STORES(union, small)
void made_twins(struct twins *, unsigned), made_nested(volatile struct nested *, unsigned, unsigned), made_halves(volatile struct halves *, unsigned);
void made_three(volatile struct three *, unsigned), made_six(volatile struct six *, unsigned), made_bytes(volatile struct bytes *, unsigned), tagged(volatile union either *, unsigned char);
unsigned right_of(const volatile struct twins *), swapped(const volatile struct twins *);
/* each stores between two neighbours, whose bytes stay */
#define TRY(K, T, ...) do { K T a[3], b[3], v = __VA_ARGS__; memset(a, 7, sizeof a), memset(b, 7, sizeof b); given_##T(a + 1, v), loaded_##T(b + 1, &v); \
	printf(#T " %d %d %d %d\n", !memcmp(a + 1, &v, SIZE_##T), !memcmp(b + 1, &v, SIZE_##T), !memcmp(a, a + 2, sizeof *a), !memcmp(a, b, sizeof *a)); } while (0)
enum { SIZE_twins = 8, SIZE_mixed = 6, SIZE_nested = 8, SIZE_halves = 4, SIZE_bytes = 2, SIZE_three = 12, SIZE_either = 8, SIZE_small = 2 };
int main(void)
{
	struct twins t[2] = { { 0, 0 }, { 8, 9 } };
	struct nested n;
	struct halves h;
	struct bytes b;
	union either e;
	struct three w;
	struct six s;
	TRY(struct, twins, { 1, 2 });
	TRY(struct, mixed, { -3, 4 });
	TRY(struct, nested, { { 5, 6 } });
	TRY(struct, halves, { 7, 8 });
	TRY(struct, bytes, { 9, 10 });
	TRY(struct, three, { 11, 12, 13 });
	TRY(union, either, { .both = { 0x141, 14 } });
	TRY(union, small, { .word = 0x4243 });
	made_twins(t, 15), made_nested(&n, 16, 17), made_halves(&h, 65535), made_bytes(&b, 18), tagged(&e, 66);
	printf("%u %u %u %u %u %u %u %u %u\n", t[0].left, t[0].right, n.only.left, n.only.right, h.left, h.right, b.left, b.right, e.tag);
	made_three(&w, 0x10002), made_six(&s, 21);
	printf("%u %u %u %u %u %u\n", w.x, w.y, w.z, s.x, s.y, s.z);
	printf("%u %u\n", right_of(t + 1), swapped(t + 1));
	return 0;
}
