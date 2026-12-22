struct In { int x, y; };
static struct In f(void) { struct In r = {7, 8}; return r; }
int main(void) { struct In a = {1, 2}; struct In v[] = {a, a, 3, 4, f(), 5}; struct In *p = &a; struct In u[] = {*p, [3] = p[0], 9}; return (sizeof v / sizeof *v != 5) + (sizeof u / sizeof *u != 5) * 2 + !(v[1].y == 2 && v[2].y == 4 && v[3].y == 8 && v[4].x == 5 && u[3].y == 2 && u[4].x == 9) * 4; }
