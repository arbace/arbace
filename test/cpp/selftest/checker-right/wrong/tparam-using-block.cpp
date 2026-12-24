namespace N { int T = 1; } template <class T> int g() { using N::T; return T; } int main() { return g<int>() - 1; } // error: shadows template parameter
