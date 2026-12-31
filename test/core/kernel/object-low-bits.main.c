/* object-low-bits.c's harness: it calls every function with a straight address and with crooked ones, all in one floor that begins at a multiple of 64, and prints a line a call: the function's name, how many bytes beside the line the address was, what the foreman was told ("nothing" if he wasn't called) and what the call gave or left behind. The last line is lift_a_stone's too: what its calls did beside.
   Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void *memcpy(void *, const void *, unsigned long);
void *memset(void *, int, unsigned long);

struct tile;
struct slab;
extern int puddles;
void press_a_stone(long *place, long stone);
long lift_a_stone(const long *place, int rain);
void paint_a_stone(long *place, long colour);
long name_the_colour(const struct tile *t);
void weigh_a_slab(struct slab *s, long weight);
long sweep_a_corner(long *place);

static char ground[128] __attribute__((__aligned__(64)));
static const char *told;
static unsigned long told_beside;
static int calls, covers;

void call_the_foreman(const char *who, unsigned long beside) { told = who; told_beside = beside; calls++; }
void cover_the_floor(int buckets) { covers += buckets; }

/* a stone, laid and read byte by byte, so that the harness itself uses no crooked address */
static void put(int at, long stone) { memcpy(ground + at, &stone, sizeof stone); }
static long get(int at) { long stone; memcpy(&stone, ground + at, sizeof stone); return stone; }

static void line(const char *name, int beside, long gave)
{
	printf("%s, %d beside: ", name, beside);
	if (calls)
		printf("%s called %d time(s) and said %lu", told, calls, told_beside);
	else
		printf("nothing");
	printf("; %ld\n", gave);
	calls = 0;
	memset(ground, 0, sizeof ground);
}

int main(void)
{
	static const int few[] = { 0, 1, 2, 4 }, wide[] = { 0, 1, 4, 8, 16 };
	for (int i = 0; i < 4; i++) {
		press_a_stone((long *)(ground + 8 + few[i]), 70 + i);
		line("press_a_stone", few[i], get(8 + few[i]));
	}
	for (int i = 0; i < 4; i++) {
		put(16 + few[i], 500 + i);
		long gave = lift_a_stone((const long *)(ground + 16 + few[i]), i + 1);
		line("lift_a_stone", few[i], gave);
	}
	for (int i = 0; i < 4; i++) {
		paint_a_stone((long *)(ground + 24 + few[i]), -9 - i);
		line("paint_a_stone", few[i], get(24 + few[i]));
	}
	for (int i = 0; i < 4; i++) {
		put(40 + few[i], 12 + i);
		long gave = name_the_colour((const struct tile *)(ground + 32 + few[i]));
		line("name_the_colour", few[i], gave);
	}
	for (int i = 0; i < 5; i++) {
		weigh_a_slab((struct slab *)(ground + 32 + wide[i]), 1000 + i);
		line("weigh_a_slab", wide[i], get(32 + wide[i]));
	}
	for (int i = 0; i < 4; i++) {
		put(56 + few[i], 20 + i);
		long gave = sweep_a_corner((long *)(ground + 56 + few[i]));
		line("sweep_a_corner", few[i], gave);
	}
	printf("lift_a_stone, all in all: %d puddles, %d covers\n", puddles, covers);
	return 0;
}
