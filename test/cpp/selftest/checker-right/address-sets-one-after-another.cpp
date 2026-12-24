// two overload sets given to one constructor template one after the other: each deduced for itself
int t(int) { return 3; } int t(long) { return 4; } int o(int) { return 0; } struct B { template <class F> B(F &&) {} };
int b(B) { return 2; } int b(int (*)(long)) { return 3; } int main() { return b(t) + b(o); }
