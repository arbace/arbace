static __attribute__ ((noinline)) int f (int a) { return a - 3; }
static __attribute__ ((copy (f))) int g (int a) { return a - 2; }
int main (void) { return f (3) + g (2); }
