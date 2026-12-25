template <class T> int g() { return [T = 2] { return T; }(); } int main() { return g<int>() - 2; }
