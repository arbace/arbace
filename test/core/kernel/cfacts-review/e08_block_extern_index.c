int i;
static void back(void) { i -= 2; }
static int f(const int *p) { extern int i; int s = 0; for (i = 0; i >= 0; i++) { s = s * 10 + p[i]; if (s > 9) break; back(); s = s * 10 + p[i]; } return s; }
int main(void) { int a[5] = {1,2,3,4,5}; return f(a + 2) != 31; }
