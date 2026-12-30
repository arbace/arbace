/* object-sites-acts-once.c's harness: `ask` below and above the bound, `port` too. Arbace's own, EPL-1.0. */
#include <stdio.h>
volatile int port;
int ask(int n) { printf("ask %d\n", n); return 2 * n; }
int called(int), stated(int), watched(int);
int main(void)
{
	for (int v = 2; v < 12; v += 7) { port = v; printf("%d\n", called(v)); printf("%d\n", stated(v)); printf("%d\n", watched(v)); }
	return 0;
}
