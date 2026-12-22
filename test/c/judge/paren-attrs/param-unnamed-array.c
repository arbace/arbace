int id(int (__attribute__((unused)) *)[3]);
int id(int (*p)[3]) { return (*p)[0]; }
int main(void) { int z[3] = {0}; return id(&z); }
