int main (void) { extern void undefined_fn (void); return 0 && (undefined_fn (), 1) ? 1 : 25; }
