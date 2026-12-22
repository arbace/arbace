int main(void) { int x = 0; if (x) goto e; [[maybe_unused]] e: __attribute__((unused)) x = 0; return x; }
