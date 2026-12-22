int g (void) { return 0; }
int main (void) { enum { A = 1 }; g (); enum { A = 2 }; return A; }
