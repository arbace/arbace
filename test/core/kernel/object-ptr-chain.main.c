/* object-ptr-chain.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct rec { int n; short s[3]; };
char room[32];
char *end(char *p) { return p + 9; }
long left(char *), before(char *), run(char *, char *, unsigned), recs(struct rec *, struct rec *), four(char *, char *), mixed(char *, char *), bytes(void *, void *);
char *moved(char *, char *); int below(char *, char *); unsigned char at(unsigned char *);
int main(void)
{
	struct rec r[9]; unsigned char b[8] = { 10, 11, 12, 13, 14, 15, 16, 17 };
	printf("%ld %ld %ld %ld\n", left(room), before(room + 5), run(room + 9, room + 2, 3), recs(r + 8, r + 1));
	printf("%ld %ld %ld\n", (long)(moved(room + 6, room + 9) - room), four(room + 9, room + 1), mixed(room + 9, room + 1));
	printf("%d %d %d %ld\n", below(room + 5, room + 4), below(room + 7, room + 4), at(b + 6), bytes(room + 12, room + 3));
	return 0;
}
