struct X { int a; int b; int z[]; };
struct X x = { .b = 40, .z = {} };
int main(void) { static struct X s = { .a = 3, .z = {} }; return (x.b != 40) + (x.a != 0) * 2 + (s.a != 3) * 4; }
