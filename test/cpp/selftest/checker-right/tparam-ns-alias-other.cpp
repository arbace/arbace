namespace N { int v = 0; } template <class T> int g() { namespace M = N; return M::v; } int main() { return g<int>(); }
