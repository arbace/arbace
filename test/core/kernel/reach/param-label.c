/* dropped: far_other */
extern int far_off(int);
static int asks(int n, int a[({ extern int far_off(int) __asm__("far_other"); 1; })]) { return a[n]; }
int asked(int x) { return far_off(x); }
