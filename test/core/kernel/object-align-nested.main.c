/* object-align-nested.c's harness. The clocks of the long shelf stand 48 marks past a bracket by this: `bookend`, 48 bytes at a multiple of 64, is in their section, and this file is linked first, so they all follow it, each three times 64 bytes long and at a multiple of 8. (48 and no odder number, for gcc on x86-64 copies a whole object of such a type by instructions that stop at an address which is no multiple of 16.)
   Each line has, for the clock that was used and for the one it was copied to, how many bytes of its members differ from what this file says they must be, and how far past a bracket it stands, as the unit says and, in brackets, as reckoned here. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct movement { long ticks; int teeth; unsigned char engraved[20]; } __attribute__((__aligned__(64)));
struct clock { short hour, minute; int chimes; struct movement works; unsigned char maker[10]; };
struct ledger { unsigned long clock[2], past_bracket[2]; };
typedef void work(int, struct ledger *);
work wind_mantel, copy_hall, copy_porch, copy_tower, wind_court, copy_pier, copy_quay;
static char bookend[48] __attribute__((__aligned__(64), __section__(".long_shelf"))) = "on the long shelf";
static const struct clock must[7] = {
	{ 1, 11, 21, { 1007, 31, "a wheel for mantel" }, "Ashdown" },
	{ 2, 12, 0x1234567, { 2000, 32, "a wheel for halls.." }, "Birch&Co" },
	{ 3, 13, 0x2345678, { 3000, 33, "a wheel for porches" }, "Coppard" },
	{ 4, 14, 0x3456789, { 4000, 34, "a wheel for towers." }, "Drummond" },
	{ 5, 15, 25, { 5009, 35, "a wheel for courts." }, "Eastlake" },
	{ 6, 16, 0x456789a, { 6000, 36, "a wheel for piers.." }, "Fairlie" },
	{ 7, 17, 0x56789ab, { 7000, 37, "a wheel for quays.." }, "Garrod" },
};
/* the bytes of the members, not those between them */
static const struct { unsigned at, size; } part[] = {
#define PART(m) { __builtin_offsetof(struct clock, m), sizeof ((struct clock *)0)->m }
	PART(hour), PART(minute), PART(chimes), PART(works.ticks), PART(works.teeth), PART(works.engraved), PART(maker),
};
static int differ(unsigned long clock, const struct clock *right)
{
	const unsigned char *a = (const unsigned char *)clock, *b = (const unsigned char *)right;
	int n = 0;
	for (unsigned p = 0; p < sizeof part / sizeof *part; p++)
		for (unsigned i = part[p].at; i < part[p].at + part[p].size; i++) n += a[i] != b[i];
	return n;
}
static void inspect(const char *name, work *w, int n, const struct clock *right)
{
	struct ledger l = { { 0, 0 }, { 99, 99 } };
	w(n, &l);
	volatile unsigned long used = l.clock[0], made = l.clock[1];
	printf("%-7s used: %d bytes wrong, %lu past a bracket (%lu); made: %d bytes wrong, %lu past a bracket (%lu)\n", name,
		differ(used, right), l.past_bracket[0], used % 64, differ(made, right), l.past_bracket[1], made % 64);
}
int main(void)
{
	unsigned bytes = 0;
	for (unsigned p = 0; p < sizeof part / sizeof *part; p++) bytes += part[p].size;
	printf("%s, %u bytes to a clock\n", bookend, bytes);
	inspect("mantel", wind_mantel, 7, &must[0]);
	inspect("hall", copy_hall, 0x1234567, &must[1]);
	inspect("porch", copy_porch, 0x2345678, &must[2]);
	inspect("tower", copy_tower, 0x3456789, &must[3]);
	printf("on the bench\n");
	inspect("court", wind_court, 9, &must[4]);
	inspect("pier", copy_pier, 0x456789a, &must[5]);
	inspect("quay", copy_quay, 0x56789ab, &must[6]);
	return 0;
}
