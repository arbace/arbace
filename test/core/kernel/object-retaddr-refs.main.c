/* object-retaddr-refs.c's hosted harness (core-kernel c2r-objects-judge). No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern char __start_userpart[], __stop_userpart[];
int user(void);
static char *noted;
void note(void *from) { noted = from; }
int main(void) { int r = user(); printf("sum %d %d\n", r, noted > __start_userpart && noted < __stop_userpart); return 0; }
