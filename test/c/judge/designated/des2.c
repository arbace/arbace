struct In { int x, y; };
struct Out { struct In a[2]; int z; };
static struct Out g = {.a[0].y = 1, 2, 3, 4};
int main(void) { struct Out w = {.a[0].y = 1, 2, 3, 4}; return !(w.a[0].x == 0 && w.a[0].y == 1 && w.a[1].x == 2 && w.a[1].y == 3 && w.z == 4) + !(g.a[0].y == 1 && g.a[1].x == 2 && g.a[1].y == 3 && g.z == 4) * 2; }
