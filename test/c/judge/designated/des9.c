struct In { int x, y; };
struct Out { struct In lo, hi; int z; };
int main(void) { struct Out w = {.lo = 1, 2, 3}; struct In v[3] = {[1] = 1, 2, 3}; struct Out u = {.hi = 4, 5, 6}; return !(w.lo.x == 1 && w.lo.y == 2 && w.hi.x == 3 && w.hi.y == 0) + !(v[1].x == 1 && v[1].y == 2 && v[2].x == 3 && v[0].x == 0) * 2 + !(u.hi.x == 4 && u.hi.y == 5 && u.z == 6) * 4; }
