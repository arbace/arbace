/* object-bytes-past.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
int body(size), copied(size), deep(size), tail(size), moved(size);
void any(char *, size), answers(size *);
size least_of(int, char *);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %d\n", (int)(e)); } while (0)
int main(void)
{
	size a[16];
	char room[64] = { 1 };
	int i;
	answers(a);
	for (i = 0; i < 16; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	TRY(body(23)); TRY(body(24)); TRY(body(25)); TRY(copied(5)); TRY(copied(6)); TRY(copied(7)); TRY(deep(8)); TRY(deep(9));
	TRY(tail(1)); TRY(tail(2)); TRY(tail(3)); TRY(moved(4)); TRY(moved(5)); TRY(least_of(1, room)); TRY(least_of(0, room));
	any(room, 40);
	printf("%d\n", room[0]);
	return 0;
}
