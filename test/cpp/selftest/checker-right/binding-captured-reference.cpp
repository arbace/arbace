int f() { int ar[2] = {7, 8}; auto [u, w] = ar; auto g = [&] { w++; return w; }; int r = g(); return r; }
int main() { }
