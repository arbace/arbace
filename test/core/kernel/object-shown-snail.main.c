/* object-shown-snail.c's harness: it defines the function with the warning, which counts its calls, has one snail picked up, lets the snail crawl up three walls and prints what each gave, and the count last.
   Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int pick_it_up(int bucket);
int crawl(int wall, int climbs, int slips);

static int seen;
void it_has_seen_you(void) { seen++; }

int main(void)
{
	printf("bucket %d\n", pick_it_up(6));
	printf("crawl %d\n", crawl(10, 3, 2));
	printf("crawl %d\n", crawl(20, 7, 1));
	printf("crawl %d\n", crawl(5, 1, 1));
	printf("seen %d\n", seen);
	return 0;
}
