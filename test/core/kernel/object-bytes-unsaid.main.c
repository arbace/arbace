/* The harness of object-bytes-unsaid.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int short_of; extern void (*taken)(char *, unsigned, unsigned);
void ask_open(char *, unsigned, unsigned), ask_far(char *, unsigned), by_open(unsigned), by_taken(unsigned), by_far(unsigned), by_none(char *, unsigned);
void keep(void *p) { unsigned *c = p; printf("%x %x %x %x\n", c[0], c[1], c[2], c[3]); }
int main(void) { char own[8] = ""; by_open(5); by_taken(9); by_far(15); by_none(own, 2); ask_open(own, 1, 1); ask_far(own, 1); taken(own, 3, 1); printf("%d %d %d %d\n", own[1], own[2], own[3], short_of); return 0; }
