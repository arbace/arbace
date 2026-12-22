struct In { int x, y; };
struct In v[] = {[1].x = 1, 9, 3, 4, 5};
struct In u[] = {[0].y = 1, 2};
int main(void) { return (sizeof v / sizeof *v != 4) + (sizeof u / sizeof *u != 2) * 2 + !(v[1].y == 9 && v[2].x == 3 && v[2].y == 4 && v[3].x == 5 && u[1].x == 2) * 4; }
