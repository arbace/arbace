int main(void) { int z = 0; void *v = &z; return *(int (__attribute__((unused)) *))v; }
