int id(int a[static __attribute__((unused)) 3]) { return a[0]; }
int main(void) { int z[3] = {0}; return id(z); }
