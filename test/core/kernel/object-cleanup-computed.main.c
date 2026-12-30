/* object-cleanup-computed.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
int calls;
int way(int x);
void let_go(int *h) { calls += 100 * *h + 1000; }
int main(void)
{
	for (int x = 0; x < 4; x++) {
		int r = way(x);
		printf("%d %d %d\n", x, r, calls);
	}
	return 0;
}
