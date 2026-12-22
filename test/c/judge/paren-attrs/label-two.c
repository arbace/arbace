int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) __attribute__((hot)) x = 0; return x; }
