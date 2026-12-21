int main(void) { int x = 1; goto e; e: __attribute__((unused)) x = 0; return x; }
