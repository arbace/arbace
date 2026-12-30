/* keep: far_other */
extern int far_off(int);
static inline int asks(int n) { switch (n) { case 1: extern int far_off(int) __asm__("far_other"); return far_off(1); } return 0; }
int asked(int x) { return far_off(x); }
