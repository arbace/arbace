int main (void) { extern void undefined_fn (void); return !(1 || (undefined_fn (), 0)); }
