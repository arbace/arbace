/* object-number-fn.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int pipe(int);
extern pipe *spare;
unsigned long number(int, char), tuned_to(int), shut_at(void); int broken(pipe *), play(int, int), tune(int), silent(int); void rebuild(int, long);
int main(void)
{
	printf("tuned %d, %lx %lx; spare %d, none %d\n", tune(5), tuned_to(1), tuned_to(2), broken(spare), broken(0));
	for (int key = 3; key >= 0; key--) printf("%d feet of it: %lx %lx, plays %d\n", key, number(key, 'c'), number(key, 'l'), play(key, 9));
	printf("numbers %lx %lx %lx, the hymn's %lx %lx\n", number(0, 's'), number(2, 's'), number(3, 's'), number(-1, 's'), number(-1, 'l'));
	rebuild(1, 0x2071); printf("rebuilt %d %lx; silent %d %d\n", play(1, 9), number(1, 's'), silent(4), silent(5));
	printf("shut %lx\n", shut_at());
	return 0;
}
