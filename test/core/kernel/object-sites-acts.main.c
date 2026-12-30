/* object-sites-acts.c's harness: what each function asks and gives, with `ask` small and large; a pointer that must not be read is NULL. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cell { int used; };
static int answer;
int ask(int n) { printf("ask %d\n", n); return answer; }
int stores(int), calls(void), adds(int), chooses(void), reads(struct cell *), tells(void), mixed(struct cell *), before(int), plain(int), inside(void), handed(void);
int main(void)
{
	for (int i = 0; i < 2; i++) {
		answer = i ? 2000 : 5;
		printf("stores %d %d\n", stores(1), stores(20)); printf("calls %d\n", calls()); printf("adds %d\n", adds(4)); printf("chooses %d\n", chooses());
		printf("reads %d\n", reads(0)); printf("tells %d\n", tells()); printf("mixed %d\n", mixed(0)); printf("before %d\n", before(6));
		printf("plain %d %d\n", plain(3), plain(40)); printf("inside %d\n", inside()); printf("handed %d\n", handed());
	}
	return 0;
}
