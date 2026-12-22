int id(int a[__attribute__((unused))]) { return a[0]; }
int main(void) { int z[3] = {0}; return id(z); }
