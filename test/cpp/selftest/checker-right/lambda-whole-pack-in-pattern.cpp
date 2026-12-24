template <class... A> int g2(A... a) { return (0 + ... + [&](auto x) { return x * 10 + (0 + ... + a); }(a)); } int main() { return g2(1, 2); }
