int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) for (; x;) { } return 0; }
