static int f (int SK, enum { SK = 1 } k) { return k; }
int main (void) { return f (2, 1); }
