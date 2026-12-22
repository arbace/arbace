extern int und(int); static inline int h(void) { return und(1); } int (*p)(void) = 1 ? 0 : h;
int main(void) { return 0; }
