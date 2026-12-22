extern void nowhere (void);
static inline void u (void) { nowhere (); }
static void v (void) { void u (void) __attribute__ ((destructor)); }
int main (void) { return 0; }
