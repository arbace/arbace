/* object-packed-aligned.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
typedef int four __attribute__((__vector_size__(16)));
struct tight { char c; four in; } __attribute__((__packed__));
int read_tight(struct tight *p);
int main(void)
{
	struct tight t = { 1, { 5, 41 } };
	printf("%d %d\n", (int)sizeof t, read_tight(&t));
	return 0;
}
