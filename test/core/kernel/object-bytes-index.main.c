/* Beside object-bytes-index.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size);
struct mix { long state[4]; size count; unsigned char store[64]; };
struct span { long from, to; short who; };
struct spans { int n; struct span row[8]; char tail[4]; };
void *fetch(size n) { return calloc(n + 256, 1); }
long from_index(struct mix *), from_step(struct mix *, size), start(struct mix *), whole(struct mix *), rows(struct spans *, int), past_end(struct spans *, unsigned), in_block(size, size), given_by(size, size);
int main(void)
{
	static struct mix m; static struct spans s;
	for (int i = 0; i < 70; i += 23) {
		m.count = i;
		printf("%ld %ld %ld %ld %ld ", from_index(&m), from_step(&m, 5), start(&m), whole(&m), rows(&s, i % 8));
		printf("%ld %ld %ld %ld %ld\n", past_end(&s, i % 6), in_block(104, i), in_block(70, i % 40), given_by(104, i), given_by(70, i % 30));
	}
	return 0;
}
