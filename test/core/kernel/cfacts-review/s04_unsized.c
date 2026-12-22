// an array declared without a length, its initializer giving it: the object is as aligned as the one of a length written, and as long
struct b { int k; double d; }; struct f { int n; int more[]; }; struct __attribute__((packed)) q { char c; int k; };
static struct b open[] = {{1, 1}, {2, 2}}, closed[2] = {{3, 1}, {4, 2}}; static int grid[][2] = {{1, 2}, {3, 4}}; static char text[] = "ab";
static struct f flex = {2, {5, 6}}; static struct q odd[] = {{1, 2}, {3, 4}}; extern int late[]; int late[] = {7, 8};
static int by_open(const struct b *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i].k; return s; }
static int by_closed(const struct b *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i].k; return s; }
static int by_local(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int by_text(const char *p) { return p[0] + p[1]; }
static int by_grid(const int (*p)[2]) { return p[1][0]; }
static int by_row(const int *p) { return p[0]; }
static int by_flex(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int by_whole(const struct f *p) { return p->n; }
static int by_odd(const int *p) { return *p; }
static int by_late(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int by_literal(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int by_one(const struct b *p) { return p->k; }
int main(void) { int l[] = {1, 2, 3}; return !(by_open(open, 2) == 3 && by_closed(closed, 2) == 7 && by_local(l, 3) == 6 && by_text(text) == 'a' + 'b'
  && by_grid(grid) == 3 && by_row(grid[1]) == 3 && by_flex(flex.more, 2) == 11 && by_whole(&flex) == 2 && by_odd(&odd[1].k) == 4 && by_late(late, 2) == 15
  && by_literal((int[]){4, 5}, 2) == 9 && by_one(&open[1]) == 2 && sizeof open == 2 * sizeof(struct b)); }
