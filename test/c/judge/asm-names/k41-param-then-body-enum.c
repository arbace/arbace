static int f (int a) { enum { a = 1 }; return 0; }
int main (void) { return f (1); }
