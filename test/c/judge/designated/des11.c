struct In { int x; struct { int p[2]; } q; };
struct In v[] = {[0].q.p[1] = 1, 2, 3, 4, [1].q = 5, 6, 7};
int m[][3] = {[0][2] = 1, 2, [2][0] = 3, 4, 5, 6};
struct In w[] = {[2].q.p = {1, 2}, 3, [0].x = 4, 5};
struct In r[] = {[0 ... 3].q.p[0] = 1, 2, 3};
int main(void) { return (sizeof v / sizeof *v != 3) + (sizeof m / sizeof *m != 4) * 2 + (sizeof w / sizeof *w != 4) * 4 + (sizeof r / sizeof *r != 5) * 8 + !(v[0].q.p[1] == 1 && v[1].x == 2 && v[1].q.p[0] == 5 && v[1].q.p[1] == 6 && v[2].x == 7) * 16 + !(m[0][2] == 1 && m[1][0] == 2 && m[2][2] == 5 && m[3][0] == 6) * 32 + !(w[2].q.p[1] == 2 && w[3].x == 3 && w[0].x == 4 && w[0].q.p[0] == 5) * 64 + !(r[3].q.p[1] == 2 && r[4].x == 3 && r[2].q.p[1] == 0 && r[2].q.p[0] == 1) * 128; }
