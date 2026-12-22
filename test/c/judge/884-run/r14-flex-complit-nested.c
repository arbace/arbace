struct X { int a; int z[]; };
struct W { struct X *p; };
int main (void) { struct W w = { &(struct X) { 1, { 2 } } }; return w.p->a - 1; }
