void g(void) { }
int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) g(); return 0; }
