extern int und(int); int main(void) { static int (*p)(int) = 0 ? und : 0; return p != 0; }
