extern int nowhere (void);
static inline int u (void) { return nowhere (); }
int main (void) { __asm__ ("" :: "i" (u)); return 0; }
