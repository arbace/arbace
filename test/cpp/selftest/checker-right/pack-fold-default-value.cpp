template <int... Is, bool B = ((Is > 0) && ...)> int g() { return B; } int main() { return g<2, 3>(); }
