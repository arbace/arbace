int main() { auto g = []<class T>(T t) { struct K { T v; }; return K{t}.v; }; return g(0); }
