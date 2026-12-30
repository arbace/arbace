/* Our own writing: data.c's other side. */
#include <stdio.h>
#include <string.h>
int far_one = 1000;
int far_fn(int x) { return x * 7; }
struct op { const char *name; int (*fn)(int); struct op *next; unsigned char tag:3, more:5; long big; };
extern struct op first; extern const char *last_byte, *const tail; extern const char nul_inside[4]; extern const short halves[3];
extern unsigned long as_number; extern int counter; extern long zeroed[9];
int weakling(int), other_name(int), start_it(void), next_id(void), has_maybe(void), walk(int), sum_all(void);
const char *name_of(int);
int in_block(void);
int main(void)
{
	printf("%d %d %d\n", start_it(), other_name(1), other_name == weakling);
	int a = next_id(), b = next_id(), c = next_id();
	printf("%d %d %d %d\n", a, b, c, has_maybe());
	for (int i = 0; i < 4; i++) printf("[%s]", name_of(i));
	printf("\n%d %d\n", walk(9), sum_all());
	printf("%d %d %s %d\n", (int)*(signed char *)last_byte, memcmp(nul_inside, "a\0b", 4), tail, as_number == (unsigned long)(halves + 2));
	printf("%d %ld %d\n", counter, zeroed[3], (int)((unsigned long)&first % 8));
	printf("%d", in_block()); printf(" %d\n", in_block());
	return 0;
}
