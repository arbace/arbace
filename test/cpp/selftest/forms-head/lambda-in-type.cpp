// std: gnu++20
// queue 872: a lambda in a template argument of a return type
template <auto N> struct B { static int v() { return N(0); } };
B<[](auto x) { return x; }> f4() { return {}; }
B<[](int x) { return x; }> f5() { return {}; }
int main() { return f4().v() + f5().v(); }
