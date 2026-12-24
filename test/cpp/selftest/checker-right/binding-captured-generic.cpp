int main() { int ar[2] = {7, 8}; auto &[u, v] = ar; auto g = [&](auto k) { return u + k; }; return g(1); }
