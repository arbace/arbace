// a row stays one of several though the innermost array around it has one: a[1][0] has a[0][0] before it
static int f(const int *p, int i) { return p[i]; }
static int g(const int *p, int i) { return p[i]; }
int main(void) { int a[2][1][3] = {{{1, 2, 3}}, {{4, 5, 6}}}, b[1][1][3] = {{{7, 8, 9}}}; return f(a[1][0], 2) != 6 || g(b[0][0], 1) != 8; }
