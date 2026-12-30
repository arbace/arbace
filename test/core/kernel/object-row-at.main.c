// The harness of object-row-at.c.
#include <stdio.h>
struct theatre { int doors; char seats[4][10]; short prices[2][3][5]; long owner; };
void seats_from(struct theatre *o, int step);
void front_from(struct theatre *o, int step);
void prices_from(struct theatre *o, long step);
void seats_back(struct theatre *o, int by);
void seats_own(int step);
void swept(struct theatre *o) { o->doors = 1; }
void counted(const char *what, long bytes) { printf("%s %ld\n", what, bytes); }

int main(void)
{
	static struct theatre town;
	static const int steps[] = { 0, 3, -4, -10, -20, -21, 20 };

	for (int i = 0; i < 7; i++) {
		printf("step %d\n", steps[i]);
		seats_from(&town, steps[i]);
		front_from(&town, steps[i]);
		prices_from(&town, steps[i] / 2);
		seats_own(steps[i]);
	}
	prices_from(&town, -11);
	for (int by = 0; by < 40; by += 13)
		seats_back(&town, by);
	seats_back(&town, 31);
	printf("doors %d\n", town.doors);
	return 0;
}
