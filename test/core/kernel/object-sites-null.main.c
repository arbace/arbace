/* object-sites-null.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
struct stage { struct stage *on; void (*work)(struct stage *, const char *, size); size done; };
struct load { size len; int kind; };
extern char text[32];
extern void (*standard)(struct stage *, const char *, size);
int rounds(struct stage *, int);
static size at;
int weigh(struct load *l) { l->len = ++at * 2; return at != 2; }
static void show(struct stage *s, const char *from, size n) { s->done += 1; printf("%.*s\n", (int)n, from); }
int main(void)
{
	struct stage c = { 0, show, 0 }, idle = { &c, 0, 0 }, a = { &idle, 0, 0 };
	c.on = &a; a.work = standard;
	sprintf(text, "a line of text");
	printf("%d\n", rounds(&a, 5));
	printf("%lu %lu %lu\n", a.done, idle.done, c.done);
	return 0;
}
