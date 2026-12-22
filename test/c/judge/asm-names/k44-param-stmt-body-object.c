int g (void) { return 0; }
static int f (int a) { g (); int a = 1; return a; }
int main (void) { return f (1); }
