// cpp-small-1224: V's inherited constructor is deleted, N has no default constructor; it had been written with an empty body, B not constructed
struct B { B(int) {} }; struct N { N(int) {} }; struct V : B { using B::B; N n; };
int main() { V v(1); }
