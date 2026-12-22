extern int und(int); static inline int h(void) { return und(1); }
int main(void) { if (0) h(); return 0; }
