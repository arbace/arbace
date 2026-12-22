extern void nowhere (void);
static inline void u (void) { nowhere (); }
int main (void) { { extern void u (void); } return 0; }
