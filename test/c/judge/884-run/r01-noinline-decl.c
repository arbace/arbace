extern void nowhere (void);
static int u (void) __attribute__ ((noinline));
static __attribute__ ((always_inline)) int u (void) { nowhere (); return 0; }
int main (void) { return 0; }
