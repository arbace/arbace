int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) if (x) return 1; return 0; }
