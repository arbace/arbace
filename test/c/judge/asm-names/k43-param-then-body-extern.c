static int f (int a) { extern int a; return 0; }
int main (void) { return f (1); }
