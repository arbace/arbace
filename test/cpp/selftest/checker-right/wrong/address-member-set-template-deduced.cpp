struct K { int m(int) { return 1; } template <class T> int m(T *) { return 2; } }; template <class F> int d(F) { return 1; }
int main() { return d(&K::m); } // error: no matching function for call
