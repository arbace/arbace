static int f (enum { SK = 1 } k) { int SK = 2; return SK + k; }
int main (void) { return f (1); }
