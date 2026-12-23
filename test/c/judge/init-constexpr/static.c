/* A constexpr object's value given whole to a member of a static object: its bytes are there first, whatever the order the objects
   are held in (at file scope ci copied some before: zero), a constexpr one's from another too; overridden in part it goes whole, the
   rest zero (gcc 15.2, -O0 and -O2), where a compound literal's other members stay (test/c/run/init-override.c). Exit 0. */
struct p { int x, y; };
struct n { int h; struct p q; int t; };
static constexpr struct p cq = {1, 2};
static constexpr struct n cn = {3, cq, 4};
static struct n a = {.q = cq, .q.x = 5}, b = {.q.x = 5, .q = cq}, c = {.q = (struct p){1, 2}, .q.x = 5}, d = {6, cq, 7}, e = cn;
struct n f = {.q = cq}, g[2] = {cn, {.q = cq}};
static int is(const struct n *v, int h, int x, int y, int t) { return v->h == h && v->q.x == x && v->q.y == y && v->t == t; }
int main(void) {
  static constexpr struct p lq = {8, 9};
  static struct n i = {.q = cq, .q.y = 7}, j = {.q.x = 5, .q = lq};
  if (!is(&a, 0, 5, 0, 0)) return 1;
  if (!is(&b, 0, 1, 2, 0)) return 2;
  if (!is(&c, 0, 5, 2, 0)) return 3;
  if (!is(&d, 6, 1, 2, 7)) return 4;
  if (!is(&e, 3, 1, 2, 4)) return 5;
  if (!is(&f, 0, 1, 2, 0)) return 6;
  if (!is(&g[0], 3, 1, 2, 4) || !is(&g[1], 0, 1, 2, 0)) return 7;
  if (!is(&i, 0, 0, 7, 0)) return 8;
  return is(&j, 0, 8, 9, 0) ? 0 : 9;
}
