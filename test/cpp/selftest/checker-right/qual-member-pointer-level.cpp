struct K { int *d; }; int main() { int *K::*a = &K::d; const int *const K::*c = a; return c == nullptr; }
