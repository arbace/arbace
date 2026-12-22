int g (void) { return 1; } int main (void) { static int x = g (); return x; }
