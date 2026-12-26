static int a __attribute__ ((aligned (64)));
static char pad, b __attribute__ ((copy (a)));
int main (void) { return a + b + pad; }
