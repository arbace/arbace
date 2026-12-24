int nf(int); class C { friend decltype(nf) fr2; }; int fr2(int x) { return x; }
int main() { }
