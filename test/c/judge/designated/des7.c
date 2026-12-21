struct In { int x, y; };
struct Out { struct In lo, hi; int z; };
int main(void) { struct Out w = {.lo.y = 1, .lo.x = 2, 3, {4, 5}, 6}; struct Out c = (struct Out) {.hi.x = 1, 2, 3}; return !(w.lo.x == 2 && w.lo.y == 3 && w.hi.x == 4 && w.hi.y == 5 && w.z == 6) + !(c.hi.x == 1 && c.hi.y == 2 && c.z == 3) * 2; }
