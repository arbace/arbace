extern int nowhere (void);
static __attribute__ ((always_inline)) __attribute__ ((noinline)) int u (void) { return nowhere (); }
int main (void) { return 0; }
