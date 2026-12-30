/* object-sites-text-away.c's harness. In `wound_twice` gcc lets nothing out and the Rust 0 bytes, so an empty letting out isn't told. Arbace's own, EPL-1.0. */
#include <stdio.h>
int wound(int, char *), wound_twice(char *), cuckoo(void);
void let_out(unsigned long much, char *spring) { if (much) printf("let out %lu\n", much); while (much) spring[--much] = '~'; }
int strike(int n) { return n * 5; }
int main(void)
{
	char spring[] = "@@@@@@@@@";
	for (int turns = 5; turns < 10; turns++) { int pull = wound(turns, spring); printf("%d %s\n", pull, spring); }
	spring[0] = '@'; int pull = wound_twice(spring); printf("%d %s\n", pull, spring);
	printf("%d\n", cuckoo());
	return 0;
}
