static int g;
static int apply(int *p, void (*cb)(void)) { *p = 1; cb(); return *p; }
static int mid(void (*cb)(void)) { return apply(&g, cb); }
static int top(int k) { void in(void) { g = k; } return mid(in); }
int main(void) { return top(7) != 7; }
