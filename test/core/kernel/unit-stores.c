/* The units' store's own program (doc/core/SPEC.md §39.8; test/core/unit_stores.ae): functions that read facts of others, a callee's type
   (use, twice), a record's layout (area, fill), a file-scope object's type (tick), with strings, a wide literal, an initializer list
   (pick: cgo's hooks for one are functions among its facts) and a block-scope static, so that an edit of one is seen by those that read it and by no other. The judge edits the marked lines. No library
   function is called, so that no musl is linked. */
struct box { int w, h; /* MEMBER */ };

static int count; /* STATIC */

int first(int a) { int b = a + 1; /* LOCAL */ return b * 2; }

int step(int x) { return x + 3; /* CALLEE */ }

int use(int x) { return step(x) * 2; }

int twice(int x) { return first(x) + first(x + 1); }

int area(struct box *b) { return b->w * b->h; }

void fill(struct box *b, int w, int h) { b->w = w; b->h = h; }

int tick(void) { count = count + 1; return count > 2; }

int alone(int n) { int s = 0; for (int i = 0; i < n; i++) s += i ^ 5; return s; }

unsigned long long wide(unsigned long long x) { return x ^ 0x9e3779b97f4a7c15ull; }

int kept(int x) { static int last = 7; int r = last; last = x; return r; }

int pick(int i) { int a[3] = { i, i + 1, 3 }; return a[i & 1]; }

const char *name(int i) { return i ? "one" : "none"; }

int main(void) {
  struct box b;
  fill(&b, 3, 4);
  tick();
  int s = first(1) + use(2) + twice(3) + area(&b) + tick() + tick() + alone(9) + pick(2);
  return (s + (int)(wide(12345) >> 60) + kept(1) + kept(2) + name((int)sizeof b > 8)[0]) & 127;
}
