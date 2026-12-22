int id(int [__attribute__((unused)) const 3]);
int id(int a[3]) { return a[0]; }
int main(void) { int z[3] = {0}; return id(z); }
