struct K { int d; }; class L : K { public: using K::d; static int K::*get() { return &L::d; } }; int main() { return L::get() == nullptr; }
