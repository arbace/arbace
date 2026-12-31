/* object-shown-jugs.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int serve(int, char *), borrow(int);
static char room[8];
int pour(char *p, int n) { return p[0] + n; }
char *lent(int n) { return room + n % 8; }
int main(void) { return serve(3, room) + borrow(6); }
