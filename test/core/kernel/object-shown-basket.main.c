/* object-shown-basket.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int carry(void), drag(void);
static char all[9];
char *basket(unsigned long n) { return all + n % 2; }
char *sack(unsigned long n) { return all + n % 3; }
int lift(char *p) { return p[0]; }
int main(void) { return carry() + drag(); }
