int main(void) { int z[3] = {0}; void *v = &z; return (*(int (__attribute__((unused)) *)[3])v)[1]; }
