int main() { int ar[2] = {7, 8}; auto &[u, v] = ar; auto g = [&] { return [&] { return u++; }(); }; g(); return ar[0]; }
