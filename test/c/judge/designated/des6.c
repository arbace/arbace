struct In { int x, y; };
struct Out { struct In a[4]; int z; };
int main(void) { struct Out w = {.a[0 ... 2].x = 1, 9, 5}; return !(w.a[0].x == 1 && w.a[0].y == 0 && w.a[1].x == 1 && w.a[1].y == 0 && w.a[2].x == 1 && w.a[2].y == 9 && w.a[3].x == 5 && w.z == 0); }
