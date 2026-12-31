/* Our own writing: sizes-told.c's other side. */
#include <stdio.h>
typedef unsigned long ul;
struct hall { long door; int seats; int row[]; };
static _Alignas(16) char room[4096]; static struct hall h = { 1, 7 };
void *fetch(ul n) { (void)n; return room + 128; }
struct hall *hall(void) { return &h; }
void see(ul n) { printf(" %ld", (long)n); }
void use(void *p) { (void)p; }
void seated(void), backed(ul, long), stepped(ul, long, long);
int main(void)
{
	printf("seated"); seated(); printf("\nbacked"); backed(80, 23); printf("\nstepped"); stepped(80, -3, 0); stepped(80, 0, 3); stepped(80, 50, 3); printf("\n");
	printf("alike"); backed(80, 7); stepped(80, 5, 3); printf("\n");
	return 0;
}
