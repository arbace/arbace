extern int nowhere (void);
static int side (void) { return 0; } int main (void) { if (__builtin_complex ((double) side (), 1.0)) return 26; return nowhere (); }
