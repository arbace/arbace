/* Our own writing (khost-1226) */
#include <stdio.h>
struct services { long head; void *get, *set, *reset; int (*own)(int); };
void fill(struct services *, void *, int (*)(int)); int has(const struct services *); int calls(const struct services *, int);
static int twice(int k) { return 2 * k; }
int main(void) { struct services s; int at; fill(&s, &at, twice); printf("%ld %d %d %d\n", s.head, has(&s), calls(&s, 20), s.set == &at); fill(&s, 0, twice); printf("%d\n", has(&s)); return 0; }
