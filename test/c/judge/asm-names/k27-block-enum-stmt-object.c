int g (void) { return 0; }
int main (void) { enum { SK = 1 }; g (); int SK = 2; return SK; }
