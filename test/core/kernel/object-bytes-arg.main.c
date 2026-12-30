/* object-bytes-arg.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
struct pair { int low; char tag[6]; };
union word { long whole; char bytes[3]; };
struct open { int n; char more[]; };
int number(int, size), number_on(int, size), pointer(char *, size), letter(char, size), record(struct pair, size), member(struct pair, size), either(union word, size), text(size);
void answers(size *, int, struct pair, struct open);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %d\n", e); } while (0)
int main(void)
{
	size a[12];
	struct pair r = { 7, "tags!" };
	union word w = { 77 };
	struct open o = { 1 };
	int i;
	answers(a, 3, r, o);
	for (i = 0; i < 12; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	TRY(number(258, 1)); TRY(number(258, 4)); TRY(number(258, 5)); TRY(number_on(258, 3)); TRY(number_on(258, 4)); TRY(pointer("x", 8)); TRY(pointer("x", 9));
	TRY(letter('a', 1)); TRY(letter('a', 2)); TRY(record(r, 12)); TRY(record(r, 13)); TRY(member(r, 5)); TRY(member(r, 6));
	TRY(either(w, 8)); TRY(either(w, 9)); TRY(text(4)); TRY(text(5)); TRY(text(6));
	return 0;
}
