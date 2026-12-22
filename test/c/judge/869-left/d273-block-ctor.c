extern void nowhere (void);
static inline void u (void) { nowhere (); }
int main (void) { extern void u (void) __attribute__ ((constructor)); return 0; }
