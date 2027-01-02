/* Our own writing: sizes-const.c's other side. */
#include <stdio.h>
typedef unsigned long ul;
struct crate { int kind; char label[16]; int load; };
struct truck { long plate; struct crate *first; };
void see(ul n) { printf(" %ld", (long)n); }
ul upto(const char *s, ul n) { ul i = 0; while (i < n && s[i]) i++; return i; }
void kept(struct crate *), carried(struct truck *), chosen(struct crate *), unknown(char *);
int main(void)
{
	struct crate c = { 3, "apples", 40 }; struct truck t = { 7, &c };
	kept(&c); carried(&t); chosen(&c); unknown(c.label); printf("\n");
	return 0;
}
