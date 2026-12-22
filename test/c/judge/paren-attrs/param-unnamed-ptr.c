int id(int (__attribute__((unused)) *));
int id(int *p) { return *p; }
int main(void) { int z = 0; return id(&z); }
