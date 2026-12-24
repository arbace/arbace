int ar[2] = {7, 8}; auto &[u, v] = ar; int main() { auto g = [] { return u; }; return g(); }
