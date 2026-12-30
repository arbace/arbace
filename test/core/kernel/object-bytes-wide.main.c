/* Beside object-bytes-wide.c: only the numbers that both stop, or both let by. */
typedef unsigned long size;
int printf(const char *, ...);
struct tray { char mark[8]; long loaves; };
void *calloc(size, size);
void *shovel(size n) { return calloc(n, 1); }
void stoke(int n) { (void)n; }
void sweep(int n) { (void)n; }
static int turn;
int which(void) { return turn++; }
void look(void *p) { (void)p; }
void too_many(size n, size any) { printf("too many: %lu %lu\n", n, any); }
void one(size), row(size), dough(size);
long leaned(void), level(void), plain(struct tray *, int), two(int), two_moved(int);
int main(void)
{
	struct tray t;
	one(5); one(100); row(5); dough(20);
	printf("%ld %ld %ld %ld %ld\n", plain(&t, 0), plain(&t, 6), two(0), two(1), two_moved(1));
	printf("%ld %ld\n", leaned(), level());
	return 0;
}
