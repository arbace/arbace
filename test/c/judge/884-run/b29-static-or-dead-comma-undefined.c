extern void undefined_fn (void);
static int x = 1 || (undefined_fn (), 0);
int main (void) { return x + 40; }
