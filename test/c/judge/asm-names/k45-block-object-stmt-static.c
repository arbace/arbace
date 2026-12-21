int g (void) { return 0; }
int main (void) { static int a = 1; g (); static int a = 2; return a; }
