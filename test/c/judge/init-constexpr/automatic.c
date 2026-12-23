/* A constexpr object's value is a constant wherever a static object's initializer asks one, whatever the object's own storage: ci ran the
   initializer before the program with the automatic object's frame empty, so the static got zeros, in silence (the review of
   c-left-3-1223, finding 1). A whole object, a member, an element, one inside another, a union, a compound literal, an enclosing
   function's. gcc 15.2.0, -O0 and -O2: 0. */
struct q { int x, y; };
struct w { struct q q; int a[3]; struct q v[2]; };
union u { int i; struct q q; };
static int is(struct q s, int x, int y) { return s.x == x && s.y == y; }
static int whole(void) {
  constexpr struct q c = {5, 6};
  constexpr struct q d = c;
  static struct q s = c, t = d, e[2] = {d, c};
  static const struct q k = (struct q)c;
  static struct w m = {.v = {[1] = c}, .q = d};
  return is(s, 5, 6) && is(t, 5, 6) && is(e[0], 5, 6) && is(e[1], 5, 6) && is(k, 5, 6) && is(m.v[1], 5, 6) && is(m.q, 5, 6) && is(m.v[0], 0, 0);
}
static int parts(void) {
  constexpr struct w c = {{5, 6}, {1, 2, 3}, {{7, 8}, {9, 10}}};
  constexpr union u u = {.q = {3, 4}};
  static struct q s = c.q, t = u.q;
  static struct w m = c;
  static union u n = u;
  static int i = c.q.y;
  return is(s, 5, 6) && is(t, 3, 4) && m.a[2] == 3 && is(m.v[1], 9, 10) && is(n.q, 3, 4) && i == 6;
}
static int made(void) {
  constexpr struct q c = {5, 6};
  static constexpr struct w m = {.q = c};
  static struct q *p = &(static struct q){1, 2};
  static struct w *l = &(static struct w){.q = c, .a = {4}};
  struct w *g = &(static struct w){.v = {c}};
  { constexpr struct q c = {8, 9}; static struct q s = c; if (!is(s, 8, 9)) return 0; }
  return is(m.q, 5, 6) && is(*p, 1, 2) && is(l->q, 5, 6) && l->a[0] == 4 && is(g->v[0], 5, 6);
}
static int nested(int n) {
  constexpr struct q c = {11, 12};
  int add(void) { static struct q s = c; return s.x += n; }
  add();
  return add();
}
static int again(int n) { constexpr struct q c = {1, 2}; static struct q s = c; s.x++; return n ? again(n - 1) : s.x; }
int main(void) {
  if (!whole()) return 1;
  if (!parts()) return 2;
  if (!made()) return 3;
  if (nested(3) != 17) return 4;
  return again(4) != 6 ? 5 : 0;
}
