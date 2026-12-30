/* object-fn-step.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef long (*Task)(long);
struct bench { Task now; Task rest[3]; };
extern Task current;
long half(long), twice(long), apart(Task, Task), picked(struct bench *), run(long, long), far(int), fixed(int);
void *ahead(Task, long), *front(int, Task), *behind(Task, unsigned char);
int order(Task, Task), sizes(Task);
Task walk(struct bench *, int), none(int);
void move(int);
static int asked;
int next(void) { asked++; return 1; }
#define FROM(p, f) ((long)((char *)(p) - (char *)(f)))
int main(void)
{
	struct bench b = { half, { 0 } };
	Task up = (Task)((char *)half + 1), w;
	printf("%ld %ld %ld\n", FROM(ahead(half, 5), half), FROM(front(-3, half), half), FROM(behind(half, 200), half));	/* 5 -3 -200 */
	printf("%ld %d %d %d %d\n", apart(up, half), order(half, up), order(up, half), order(half, half), sizes(half));	/* 1 5 2 2 11 */
	w = walk(&b, 2);
	printf("%ld %ld %ld %ld %ld\n", FROM(w, half), FROM(b.now, half), FROM(b.rest[0], half), FROM(b.rest[1], half), FROM(b.rest[2], half));	/* 2 1 0 0 6 */
	move(7);
	printf("%ld %ld %d\n", FROM(current, twice), picked(&b), asked);	/* 8 1 1 */
	printf("%ld %d %ld %ld %ld\n", run(9, 10), none(1) == 0 && none(0) == 0, far(48), fixed(1), fixed(0));	/* 25 1 48 2 3 */
	return 0;
}
