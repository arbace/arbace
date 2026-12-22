int main(void) { int x = 0; if (x) goto e; e: __attribute__((unused)) __asm__(""); return 0; }
