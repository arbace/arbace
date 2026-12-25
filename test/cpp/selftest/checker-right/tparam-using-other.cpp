namespace N { int U = 1; } template <class T> int g() { using N::U; return U; } int main() { return g<int>() - 1; }
