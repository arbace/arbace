struct X { int a; int z[]; };
struct X *p = &(struct X) { 1, { 2, 3 } };
int main (void) { return p->a - 1 + p->z[1] - 3; }
