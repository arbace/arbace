/* object-plain-fn.c's caller. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int given(int x) { return x - 7; }
int grown(unsigned); int settled(int); long crossed(long, long); int *place(unsigned); int through(int);
extern int (*chosen)(int); int follows(const int *); int counts(void); int *at_count(void); int carried(void); int stated(int); int loads(const int *); int asks(int); int by_call(const int *, int);
int main(void)
{
	int v = 41;
	counts();
	printf("%d %d %ld %d %d %d\n", grown(1000), settled(5), crossed(14, 3), *place(13) + 10 * *at_count(), through(300), chosen(77));
	printf("%d %d %d %d %d %d\n", follows(&v), counts(), carried(), loads(&v), stated(6) + asks(10), by_call(&v, 9));
	return 0;
}
