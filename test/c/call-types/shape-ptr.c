#include <stdio.h>
struct pt { float x, y, z; }; struct rgb { unsigned char r, g, b; }; struct mix { long n; double w; };
typedef struct pt (*move_fn)(struct pt, void *); typedef double (*weigh_fn)(struct mix, struct rgb);
void each(struct pt *p, int n, move_fn f, void *ctx) { for (int i = 0; i < n; i++) p[i] = f(p[i], ctx); }
double total(const struct mix *m, int n, weigh_fn f) { double s = 0; struct rgb c = {1, 2, 3}; for (int i = 0; i < n; i++) s += f(m[i], c); return s; }
struct pt c_flip(struct pt p, void *ctx) { struct pt r = {-p.x, -p.y, p.z + *(int *)ctx}; return r; }
move_fn pick(int k) { return k ? c_flip : 0; }
