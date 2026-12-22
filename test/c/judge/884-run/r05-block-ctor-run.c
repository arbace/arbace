static int hit;
static inline void u (void) { hit = 7; }
int main (void) { extern void u (void) __attribute__ ((constructor)); return hit; }
