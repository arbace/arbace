// The C beside object-bells-hung.c: it counts the records of the section.
#include <stdio.h>
#include <string.h>

struct bell { const char *hour; int rung; };
extern struct bell __start_bells[] __attribute__((__visibility__("hidden"))), __stop_bells[] __attribute__((__visibility__("hidden")));

void noon(int n);
void vespers(int n);
int midnight(int n);
int matins(int n);
int storm(int n);

void heard(struct bell *b) { printf("%s, %d\n", b->hour, b->rung); }
int wind(int n) { printf("wind %d\n", n); return n; }

int main(void)
{
	static const char *const hours[] = { "matins", "midnight", "noon", "storm", "vespers" };

	noon(2);
	vespers(0);
	vespers(3);
	printf("%d\n", midnight(4));
	printf("%d\n", matins(5));
	printf("%d\n", storm(6));
	printf("%d\n", storm(9));
	for (int i = 0; i < 5; i++)
		for (struct bell *b = __start_bells; b < __stop_bells; b++)
			if (!strcmp(b->hour, hours[i]))
				printf("hung: %s, %d\n", b->hour, b->rung);
	return 0;
}
