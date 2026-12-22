static int f (enum { SK = 1 } k, int SK) { return SK + k; }
int main (void) { return f (1, 2); }
