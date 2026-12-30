/* object-sites-warned-idle.c's harness: what each gives, and what was counted. gcc makes the calls at -O2 alone. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int counted;
static int turns;
int next(void) { return ++turns; }
int cut(int, int), three(void), nine(void), eight(void);
int main(void) { printf("%d %d %d\n", cut(5, 2), cut(3, 8), three()); printf("%d", nine()); printf(" %d\n", counted); printf("%d", eight()); printf(" %d\n", turns); return 0; }
