/* Our own writing. nobj-refused: its declaration makes an error */
static inline __attribute__((__always_inline__)) int rung(int n) { extern void broken(void) __attribute__((__error__("no such rung"))); if (n < 1 || n > 8) broken(); return n * 30; }
int height(const int *p) { return rung(*p); }
