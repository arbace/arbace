int id(int (__attribute__((unused)) x)[3]) { return x[0]; }
int main(void) { int z[3] = {0}; return id(z); }
