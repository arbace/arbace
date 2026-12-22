struct X { int a; int z[]; };
int main (void) { return ((static struct X) { 1, { 2, 3 } }).a - 1; }
