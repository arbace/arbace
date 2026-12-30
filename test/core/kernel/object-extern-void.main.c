/* object-extern-void.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
/* the river in 24 paces; the ford and the mill are places in it */
struct { char deep[24]; } river __asm__("weir") = { "aabbccddeeffgghhiijjkkl" };
extern char ford[], mill[];
__asm__(".globl ford\n.set ford, weir + 7\n.globl mill\n.set mill, weir + 18");
unsigned char raft[4];
int passed(const void *), cry(int);
long from_ford(int);
const void *mark(unsigned int);
void *raft_at(unsigned long);
int cried(const void *mark) { return *(const char *)mark - 'a' + 1; }
int main(void)
{
	for (int pace = 0; pace < 24; pace++) printf("%d", passed(river.deep + pace));
	printf("\n%ld %ld\n", from_ford(0), from_ford(1));
	printf("%d %d\n", cry(0), cry(100));
	for (unsigned int i = 0; i < 5; i++) printf("%d ", (int)((const char *)mark(i) - river.deep));
	printf("%d %d\n", raft_at(0) == raft, raft_at(3) == raft + 3);
	return 0;
}
