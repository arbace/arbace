/* Beside object-size-told.c: what the rows speak of (`weathered`, `counted`, a haul too long) isn't run, for the two differ there. */
typedef unsigned long size;
int printf(const char *, ...);
static char yard[64];
void *moored(size n) { return n > 64 ? 0 : yard; }
void measured(int who, size planks) { printf("%d measured %lu\n", who, planks); }
void unmeasured(int who) { printf("%d unmeasured\n", who); }
void tally(int who, int known) { (void)who; (void)known; }
void known(void), stranger(char *), counted(char *, int), hauled(int, size);
int main(void) { known(); stranger(yard); counted(yard, 1); hauled(1, 5); return 0; }
