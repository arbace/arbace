template <bool B> int g(int x) noexcept(B) { return x; } int (*q)(int) noexcept = &g<true>;
int main() { }
