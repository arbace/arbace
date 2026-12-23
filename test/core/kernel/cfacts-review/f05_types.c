// volatile through a pointer's own type, an array of volatile, a constant structure's member, a call at another type, packed inside
struct in { char c; int i; } __attribute__((packed)); struct out { long l; struct in in; int tail[1]; int last[2]; };
static int vol(volatile int *p) { return *p; }
static int row(volatile int (*p)[2]) { return (*p)[1]; }
static void keep(int *p, int c) { if (c) *p = 1; }
static int old(int *p) { return *p; }
static int inner(const int *p) { return *p; }
static int tail(const int *p, int i) { return p[i]; }
static int last(const int *p, int i) { return p[i]; }
static int rows(const int *p, int i) { return p[i]; }
static const struct out fixed = {1, {2, 3}, {4}, {5, 6}};
int main(void) { volatile int v[2] = {1, 2}; int x = 1, m[2][2] = {{1, 2}, {3, 4}}; struct { int a; } s = {1};
  keep((int *) &fixed.tail[0], 0); keep(&x, 1);
  return vol(v) + row(&v) + old(&s.a) + inner(&fixed.in.i) + tail(fixed.tail, 0) + last(fixed.last, 1) + rows(m[1], 1) != 1 + 2 + 1 + 3 + 4 + 6 + 4; }
