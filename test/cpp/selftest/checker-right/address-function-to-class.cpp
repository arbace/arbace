// one function's name given to a class parameter whose converting constructor takes a pointer to function ([over.ics.user])
int h(int a) { return a + 2; } struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} }; int call(H x) { return x.p(4); }
int main() { return call(h) + call(&h); }
