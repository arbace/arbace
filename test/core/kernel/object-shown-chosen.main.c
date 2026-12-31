/* object-shown-chosen.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int lunch(long, char *), feast(long, char *);
int serve(long n, const char *pot) { return (int)n + pot[1]; }
int main(void) { char big[64] = { 0 }; return lunch(3, big) + feast(9, big); }
