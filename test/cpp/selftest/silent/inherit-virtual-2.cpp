// cpp-inherit-virtual-1224: the branch's own probe (the queue's 42857c7915): V2 : virtual B2 inheriting its constructors, D3 again, E4 and F5 calling them as a base's
// A constructor inherited through a virtual base: who constructs the virtual base, and the inheriting constructors' symbols.
extern "C" int printf(const char *, ...); // (for <cstdio>: this route reads no system header)
struct B2 {
  int b;
  B2(int x) : b(x) { printf("B2(%d)\n", x); }
  B2(int x, int y) : b(x * 10 + y) { printf("B2(%d, %d)\n", x, y); }
  B2() : b(-1) { printf("B2()\n"); }
};
struct V2 : virtual B2 {
  int v = 7;
  using B2::B2;
};
// a further derived class: it inherits V2's inherited constructors; the virtual base B2 is constructed by the most derived class
struct D3 : V2 {
  int d = 9;
  using V2::V2;
};
// a further derived class without using: V2's constructor called from its own; B2 by its default constructor (V2's arguments dropped)
struct E4 : V2 {
  E4() : V2(5) { printf("E4()\n"); }
};
// the virtual base named by the most derived class
struct F5 : V2 {
  F5() : B2(3, 4), V2(6) { printf("F5()\n"); }
};
int main() {
  V2 a(1);
  printf("a %d %d\n", a.b, a.v);
  V2 a2(1, 2);
  printf("a2 %d %d\n", a2.b, a2.v);
  D3 c(2);
  printf("c %d %d %d\n", c.b, c.v, c.d);
  D3 c2(3, 4);
  printf("c2 %d %d %d\n", c2.b, c2.v, c2.d);
  E4 e;
  printf("e %d %d\n", e.b, e.v);
  F5 f;
  printf("f %d %d\n", f.b, f.v);
  return 0;
}
