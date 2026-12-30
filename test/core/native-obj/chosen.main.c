/* Our own writing: chosen.c's other side. */
#include <stdio.h>
extern struct bench { long reach; int (*files)(int); unsigned char deep; int (*turns)(int), (*beats)(int); int teeth; } bench;
extern const long bytes; extern const int order[7], there[2]; extern int (*const checked[2])(int); int run(int);
int absent_one(int x) { return x * 2; }
int main(void)
{
	printf("%d %d %d %d %ld %d %ld\n", bench.turns(4), bench.beats == 0, bench.files(5), bench.teeth, bench.reach, bench.deep, bytes);
	for (int i = 0; i < 7; i++) printf("%d ", order[i]);
	printf("%d %d %d %d ", there[0], there[1], checked[0](7), checked[1](8));
	printf("%d %d\n", run(0), run(3));
	return 0;
}
