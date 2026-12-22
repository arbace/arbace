extern int nowhere (void);
static __attribute__ ((noinline)) __attribute__ ((always_inline)) int u (void) { return nowhere (); }
int main (void) { return 0; }
