static int cl(int n);
static int k(int *p, int n) { *p = n; if (n) cl(n - 1); return *p; }
static int cl(int n) { return k(&(static int){7}, n); }
int main(void) { return cl(3) != 0; }
