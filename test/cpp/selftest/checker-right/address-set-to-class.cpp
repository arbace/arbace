// an overload set given to a class parameter: the converting constructor's parameter type chooses its function ([over.ics.user] with [over.over]/1)
int h(int a) { return a + 2; } int h(long a) { return a + 3; } template <class T> int k(T a) { return 1; } int k(char) { return 2; }
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} }; int call(H x) { return x.p(4); }
int main() { return call(h) + call(&h) + call(k) + call(&k); }
