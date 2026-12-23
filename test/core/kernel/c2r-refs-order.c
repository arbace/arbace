// A read beside a call that writes the same object, in the caller and in a callee, and an array decayed into a printed parameter, from
// a member and from a row: the read keeps ci's order, the slice starts at the element C names (SPEC.md §15.7.2).
// c2r-ref: bump.b ref-mut
// c2r-ref: both.b ref-mut
// c2r-ref: other.b ref-mut
// c2r-ref: push.v slice-mut
// c2r-ref: rows.y ref-mut
// c2r-ref: head.v ref
// c2r-ref: add.v ref-mut
// c2r-ref: line.v - row-of-array
// c2r-ref: set.v slice-mut
// c2r-ref: back.v slice-mut
// c2r-ref-safe: bump both other push head add rows
// (no `b.tag += bump(&b)`: c2r reads b.tag before the call and stores after it, references or not; C17 6.5.16.2p3 forbids that)
#include <stdio.h>
struct s { int tag; int a[4]; double d; };
static int bump(struct s *b) { b->tag += 10; b->a[1]++; b->d *= 2; return b->tag; }
static int both(struct s *b) { return b->tag + bump(b); }
static int other(struct s *b) { int r = bump(b) - b->tag * 3; r = r * 100 + (b->d < bump(b)); return r + b->a[bump(b) & 3]; }
static int push(int *v, int n) { int t = v[0]; for (int i = 0; i < n; i++) v[i] += i + 1; return t * 10 + v[1]; }
static int head(const int *v) { return *v; }
static void add(int *v, int n) { *v += n; }
static int line(const int *v) { return v[0] + v[2]; }
static int rows(struct s *y) { return y->a[2] + push(y->a, 4) * 100 + push(y->a + 1, 2) + head(&y->a[3]) + y->a[2]; }
// an element's address moved back to the first: the slice itself, no borrow of it
static void set(int *v, int x) { v[0] = x; v[1] += x; }
static void back(int *v) { set(&v[1] - 1, 8); set((v + 2) - 2, v[2]); set(&v[2], 7); }
int main(void) {
  struct s b = {1, {5, 6, 7, 8}, 1.5}, y = {2, {1, 2, 3, 4}, 0}, z[2] = {{0, {1, 2, 3, 4}, 0}, {3, {50, 60, 70, 80}, 4}};
  int m3[2][3] = {{1, 2, 3}, {4, 5, 6}}, m2[3][3] = {{1, 2, 3}, {40, 50, 60}, {700, 800, 900}}, i = 2;
  int r = b.tag + bump(&b);
  printf("%d %d\n", r, b.tag);
  r = bump(&b) * 1000 + b.tag; printf("%d\n", r);
  r = both(&b); printf("%d %d\n", r, b.tag);
  r = b.a[1] * 1000 + (b.tag == bump(&b)) + b.a[1]; printf("%d\n", r);
  r = b.tag * 10 + bump(&b); printf("%d %.1f\n", r, b.d + bump(&b));
  r = other(&b); printf("%d %d\n", r, b.tag);
  r = y.a[0] + push(y.a, 4) + y.a[0]; printf("%d %d %d\n", r, y.a[0], y.a[3]);
  r = m2[1][0] + head(m2[1]) * 10 + line(m3[1]); add(m2[1], r); add(m2[i], 3); add(*m2, 4); add(m2[0] + 2, 6); printf("%d %d %d %d\n", r, m2[0][0], m2[1][0], m2[2][0]);
  r = head(m2[i]) + head(m2[i - 1]) + head(z[1].a) + head(m2[0] + 1) + head(m2[0] + 2); printf("%d %d\n", r, m2[2][1]);
  r = push(z[1].a, 2) + push(z[i - 2].a, 2); printf("%d %d %d\n", r, z[1].a[0], z[0].a[0]);
  r = rows(&y); printf("%d\n", r);
  for (int k = 0; k < 4; k++) printf("%d ", y.a[k] + z[1].a[k]);
  printf("\n");
  int w[4] = {1, 2, 3, 4};
  back(w); set(&w[1] - 1, 2);
  printf("%d %d %d %d\n", w[0], w[1], w[2], w[3]);
  return 0;
}
