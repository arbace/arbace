/* Our own writing: sizes-loud.c's other side. */
#include <stdio.h>
typedef unsigned long ul;
static _Alignas(16) char room[4096];
extern char big[9];
void *fetch(ul n) { (void)n; return room; }
void see(int k, ul n) { printf(" %d:%ld", k, (long)n); }
void use(void *p) { (void)p; printf("\n"); }
void loud(char *), before(void), part(void), running(ul), twice(void), pointed(void);
int main(void)
{
	before(); use(0); part(); use(0); running(80); running(3); twice(); use(0); pointed(); use(0); loud(big); use(0);
	return 0;
}
