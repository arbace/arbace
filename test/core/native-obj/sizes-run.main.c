/* Our own writing: sizes-run.c's other side. */
#include <stdio.h>
#include <string.h>
typedef unsigned long ul;
struct hall { long door; int seats; char sign[20]; long key; int row[]; };
struct attic { char box[24]; int lamps[4]; char dust[40]; } attic;
static _Alignas(16) char room[4096], other[4096]; static int turn; static struct hall *where;
void *fetch(ul n) { (void)n; return turn++ % 2 ? other + 128 : room + 128; }
void *rack(unsigned n, unsigned m) { return fetch((ul)n * m); }
void see(int level, ul n) { printf(level ? " %ld" : ":  %ld", (long)n); }
void use(void *p) { (void)p; }
struct hall *hall(void) { return where; }
int count(void) { static int k; return ++k; }
struct shelf { char *jar; ul tins; } *shelf(void) { static struct shelf s; return &s; }
void stop(void) { printf(" stop"); }
#define EACH(F) \
	F(counted, (void)) F(counted_on, (ul)) F(given, (ul)) F(given_two, (unsigned, unsigned)) F(given_int, (int)) F(flexible, (ul)) F(member, (ul)) F(member_first, (ul)) \
	F(moved, (ul, ul)) F(moved_named, (ul)) F(moved_back, (ul, int)) F(looped, (ul, int)) F(chosen, (int, ul)) F(chosen_blocks, (int, ul, ul)) F(either, (int)) F(unknown, (char *)) \
	F(handed, (ul)) F(handed_on, (ul, ul)) F(handed_part, (ul)) F(handed_counted, (void)) F(handed_known, (void)) F(handed_unknown, (char *)) F(not_inlined, (ul)) F(stored_twice, (ul, ul)) \
	F(copy, (ul, const char *, ul)) F(part_on, (ul, long)) F(part_twice, (ul, long, long)) F(handed_part_on, (ul, long)) F(handed_named, (long)) F(handed_back, (ul, long)) F(by_rows, (unsigned, unsigned)) F(by_sum, (ul)) \
	F(handed_crowd, (ul)) F(handed_beside, (ul)) F(handed_after, (ul)) F(handed_deep, (ul, int)) F(in_place, (ul)) F(in_member, (ul))
#define SAY(f, a) void f a;
EACH(SAY)
#define RUN(f, ...) (printf(#f "(" #__VA_ARGS__ ")"), f(__VA_ARGS__), putchar('\n'))
int main(void)
{
	static struct hall h; where = &h;
	const int seats[] = { 0, 7, -3, 100 };
	for (int i = 0; i < 4; i++) { h.seats = seats[i]; printf("%d ", seats[i]); RUN(counted); RUN(handed_counted); RUN(counted_on, 0); RUN(counted_on, 5); RUN(counted_on, 101); }
	const ul ns[] = { 0, 1, 8, 24, 30, 40, 80, 200 };
	for (int i = 0; i < 8; i++) {
		ul n = ns[i]; printf("n %lu\n", n);
		RUN(given, n); RUN(given_two, n, 3); RUN(given_int, (int)n); RUN(flexible, n); RUN(member, n); RUN(member_first, n);
		RUN(moved, n, 0); RUN(moved, n, 9); RUN(moved, n, 500); RUN(moved_named, n); RUN(moved_back, n, 0); RUN(moved_back, n, 7); RUN(moved_back, n, 16); RUN(looped, n, 0); RUN(looped, n, 5);
		RUN(chosen, 0, n); RUN(chosen, 1, n); RUN(chosen_blocks, 0, n, 11); RUN(chosen_blocks, 1, n, 11);
		/* (a part that the block doesn't reach is none: gcc counts on from what it had before the first step. A second step in front of a part or a block: refused-run-size.c) */
		static const long steps[] = { 0, 3, 39, 60, -1, -39, -44, -60 };
		for (int k = 0; k < 8 && n >= 80; k++) { long i = steps[k]; printf("%ld ", i); RUN(part_on, n, i); if (i >= -40) RUN(handed_part_on, n, i); if (i > 2) RUN(part_twice, n, i, 0); if (i > 2 && i < 40) RUN(part_twice, n, i, 2); if (i >= 0 && i < 20) RUN(handed_back, n, i); }
		RUN(by_rows, n, 4); RUN(by_sum, n); RUN(handed_crowd, n); RUN(handed_beside, n); RUN(handed_after, n); RUN(handed_deep, n, 0); RUN(handed_deep, n, 1); RUN(in_place, n); RUN(in_member, n);
		RUN(handed, n); RUN(handed_on, n, 0); RUN(handed_on, n, 9); RUN(handed_part, n); RUN(not_inlined, n); RUN(stored_twice, n, 13); RUN(copy, n, "0123456789", 9);
	}
	for (long i = -34; i < 45; i += 11) { printf("%ld ", i); RUN(handed_named, i); }
	RUN(given_two, 0xffffffffu, 0xffffffffu); RUN(given_int, -9); RUN(either, 0); RUN(either, 1); RUN(unknown, room); RUN(handed_known); RUN(handed_unknown, room);
	return 0;
}
