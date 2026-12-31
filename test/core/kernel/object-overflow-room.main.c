/* object-overflow-room.c's harness: every cell is an object of the type that is stored (or its other sign's), with a neighbour that must stay. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int lent(void), turn(int, long, int, unsigned *), turn_wide(int, unsigned long, int, long long *), pour(int, unsigned long, int, void *), pour_int(int, long, int, void *);
int part(int, long, int, short *), part_long(int, long, int, int *), bare(long, int, int *);
static const long ends[] = { 0, 1, -1, 7, -128, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000003, 0x7fffffffffffffff, -0x7fffffffffffffff - 1 };
int main(void)
{
	const int n = sizeof ends / sizeof *ends;
	printf("%d\n", lent());
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++) {
			long a = ends[i];
			int b = ends[j], c = 9, over = bare(a, b, &c);
			printf("%d %d: %d %x\n", i, j, over, c);
			for (int how = 0; how < 3; how++) {
				int t[2] = { 9, 9 };
				unsigned u[2] = { 9, 9 };
				long long w = 9, q[2] = { 9, 9 };
				unsigned long l[2] = { 9, 9 };
				long p[2] = { 9, 9 };
				over = turn(how, a, b, (unsigned *)t) + 2 * turn_wide(how, a, b, &w) + 4 * pour(how, a, b, l);
				over += 8 * pour_int(how, a, b, u) + 16 * part(how, a, b, (short *)p) + 32 * part_long(how, a, b, (int *)q);
				printf(" %d %x %x %llx %lx %lx %x %x %lx %lx %llx %llx\n", over, t[0], t[1], w, l[0], l[1], u[0], u[1], p[0], p[1], q[0], q[1]);
			}
		}
	return 0;
}
