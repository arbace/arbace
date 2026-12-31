/* object-sites-each.c's harness (core-kernel c2r-objects-judge): the kernel has such a function in another file, as here. Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
extern int noon(int), dusk(int), ring(int, int);
static int casts;
int cast(void) { return ++casts; }
int strike(int bell, int times) { return bell * 100 + times; }
int main(void) { printf("%d %d %d ", noon(1), dusk(1), ring(1, 3)); printf("%d\n", casts); return 0; }
