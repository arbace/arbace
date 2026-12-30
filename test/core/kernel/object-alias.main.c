/* object-alias.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct id { unsigned vendor, product; const char *name; };
struct step { unsigned short at; unsigned char by; };
extern const struct id device_table[];
extern const struct step step_table[4];
extern int shared_level, plain_name, third_name, soft_level;
unsigned walk(void);
int read_level(void), raise_limit(int), same_limit(void), twice_too(int), twice_soft(int), firm(int), firm_too(int), by_names(int), inline_called(int), inline_weak(int);
int main(void)
{
	unsigned n = 0, s = 0;
	for (const struct id *p = device_table; p->vendor; p++) n = n * 100 + p->vendor * 10 + p->product + (unsigned)p->name[0];
	for (int i = 0; i < 4; i++) s += step_table[i].at * step_table[i].by;
	printf("table %u, steps %u %u\n", n, s, walk());	/* (12+111)*100+34+116 = 12450, 300 300 */
	printf("level %d", read_level());			/* 4 */
	shared_level = 9;
	printf(" %d\n", read_level());				/* 9 */
	printf("names %d\n", (&plain_name == &shared_level) + (&third_name == &shared_level) * 2 + (&soft_level == &shared_level) * 4);	/* 7 */
	printf("limit %d %d\n", raise_limit(3), same_limit());	/* 906 1 */
	printf("twice %d %d %d\n", twice_too(5), twice_soft(5), twice_too == twice_soft);	/* 19 19 1 */
	printf("firm %d %d\n", firm_too(5), firm_too == firm);	/* 4 1 */
	printf("by %d\n", by_names(3));				/* 15 + 1500 + 20000 = 21515 */
	printf("inline %d %d\n", inline_called(1), inline_weak(2));	/* 900 10 */
	return 0;
}
