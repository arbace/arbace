struct __attribute__((packed)) e { long b; int a; };
union u { struct e p[2]; long l; };
static int f(const long *p) { return (int)*p; }
static int g(const long *p) { return (int)*p; }
int main(void) { union u v = {{{1, 2}, {3, 4}}}; return f(&v.p[1].b) != 3 || g(&v.p[0].b) != 1 || (long)&v.p[1].b % 8 != 4; }
