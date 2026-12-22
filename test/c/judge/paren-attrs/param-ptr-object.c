int id(int *(__attribute__((unused)) x)) { return *x; }
int main(void) { int z = 0; return id(&z); }
