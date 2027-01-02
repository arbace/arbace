/* Our own writing: sizes-in-order.c's other side. */
#include <stdio.h>
unsigned long in_nest(void), in_roost(void), in_nest_plain(void);
int main(void) { printf("nest %ld %ld roost %ld\n", in_nest(), in_nest_plain(), in_roost()); return 0; }
