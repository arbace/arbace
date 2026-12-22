int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) { x = 0; } return x; }
