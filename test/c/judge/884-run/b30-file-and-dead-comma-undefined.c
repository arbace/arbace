extern void undefined_fn (void);
int y = 0 && (undefined_fn (), 1);
int main (void) { return y + 25; }
