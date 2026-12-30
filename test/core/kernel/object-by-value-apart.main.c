/* object-by-value-apart.c's harness, for its mutant. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct bits { unsigned int low : 5, high : 7; };
struct __attribute__((packed)) entry { unsigned char tag; struct bits in; };
struct __attribute__((packed)) three { unsigned short a; unsigned char b; };
struct threes { struct three t[2]; };
struct padded { unsigned int a : 3; } __attribute__((aligned(16)));
extern int given(struct entry, int), pair(struct threes, int), wide(struct padded, int), call(const struct entry *), through(const struct entry *), direct(const struct entry *);
extern struct entry made(int);
extern void *address(void);
int taker(struct entry e, int n) { return e.tag * 10 + e.in.high + n; }
int (*hook)(struct entry e, int n) = taker;
int main(void)
{
	struct entry e = { 9, { 1, 70 } }; struct threes t = { { { 1, 2 }, { 300, 4 } } }; struct padded p = { 5 };
	printf("%d %d %d\n", given(e, 2), pair(t, 3), wide(p, 4));
	printf("%d %d %d %d\n", call(&e), through(&e), direct(&e), ((int (*)(struct entry, int)) address())(e, 5));
	e = made(33);
	printf("%d %d %d\n", e.tag, e.in.low, e.in.high);
	return 0;
}
