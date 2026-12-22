int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) f: __attribute__((unused)) x = 0; if (x) goto f; return x; }
