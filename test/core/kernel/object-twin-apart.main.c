/* Beside object-twin-apart.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size);
void *spin(size yards) { return calloc(yards + 64, 1); }
void *rope(size), *net(size), *sail(size);
long rope_of_eight(void), rope_kept(size), net_kept(void), sail_kept(void), knots(void);
int main(void)
{
	printf("%ld %ld %ld\n", rope_of_eight(), rope_kept(3), rope_kept(11));
	printf("%ld %ld %ld %d\n", net_kept(), sail_kept(), knots(), rope(1) && net(1) && sail(1));
	return 0;
}
