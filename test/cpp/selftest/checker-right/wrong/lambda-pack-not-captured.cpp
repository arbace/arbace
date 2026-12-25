template <class... A> int g1(A... a) { return ([](auto... b) { return (0 + ... + b) * 10 + (0 + ... + a); }(a...)); } int main() { return g1(1, 2, 3); }
// error: cannot convert
