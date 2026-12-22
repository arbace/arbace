struct In { int x, y; };
struct Out { struct In lo, hi; int z; };
int main(void) { struct Out w = {.lo.x = 1, 9, .z = 5}; return !(w.lo.x == 1 && w.lo.y == 9 && w.hi.x == 0 && w.hi.y == 0 && w.z == 5); }
