// The harness of object-bytes-ahead.c: each caller with the first element, one further in, the last, one past the end and two before it.
#include <stdio.h>
struct garden { int number; unsigned char bed[64]; short rows[12]; int visits; };
long garden_boxes(struct garden *g, int plant);
int garden_side(int row, struct garden *g);
long garden_left(const struct garden *g, long plant);

void counted(const char *who, long left)
{
	printf("  %s: %ld bytes left\n", who, left);
}

int main(void)
{
	static struct garden g = { .number = 3 };
	static const int plants[] = { 0, 5, 63, 64, -1, -8 }, rows[] = { 0, 5, 11, 12, -1, -8 };

	for (int i = 0; i < 6; i++) {
		long boxes = garden_boxes(&g, plants[i]);
		int side = garden_side(rows[i], &g);

		printf("plant %d: boxes %ld, left %ld\n", plants[i], boxes, garden_left(&g, plants[i]));
		printf("row %d: side %d\n", rows[i], side);
	}
	printf("visits %d\n", g.visits);
	return 0;
}
