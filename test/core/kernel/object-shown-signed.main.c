/* object-shown-signed.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int board(char *), slip(char *, int);
int written(char *p) { p[0] = 'c'; return p[0] + 1; }
int main(void) { char wall[16]; return board(wall) + slip(wall, 2); }
