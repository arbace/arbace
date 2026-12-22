// std: gnu++17
// after-tag 240 (libstdc++'s 83658.cc): an aggregate with a base class, its list empty; the base's element is the tree's alone
struct B { int v = 3; };
struct E : B { };
struct F : B { int w = 4; };
E e {};
E g () { return E {}; }
int h (F f) { return f.v + f.w; }
int main () {
  E b {};
  F f {};
  E *p = new E {};
  E c {{}};
  F d {{5}, 6};
  return (e.v != 3) + 2 * (g ().v != 3) + 4 * (b.v != 3) + 8 * (p->v != 3) + 16 * (h (F {}) != 7) + 32 * (f.w != 4) + 64 * (c.v != 3) + 128 * (d.v + d.w != 11);
}
