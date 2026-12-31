/* object-shown-cloth.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int cut(long), strip(long), hem(long);
int sew(const char *p, long n) { return p[0] + n; }
int main(void) { return cut(4) + strip(5) + hem(3); }
