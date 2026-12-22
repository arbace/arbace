extern void nowhere (void);
static inline void u (void) { nowhere (); }
int main (void) { int x; __asm__ ("" : "=r" (x) : "i" (u)); return 0; }
