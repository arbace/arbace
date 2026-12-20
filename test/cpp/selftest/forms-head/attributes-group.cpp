// std: gnu++20
// queue 872: the attributes before a class defined in a declaration with declarators are the declarators'
// text: {:attribute 2, :overlap 4, :unaccounted 1, :record 1}
struct S {
  [[no_unique_address]] struct {} a;
  struct {} b [[no_unique_address]];
  struct {} c [[no_unique_address]], d;
  [[no_unique_address]] struct {} e, f;
  __attribute__((aligned(8))) struct { int q; } g;
  __attribute__((aligned(8))) struct { int q; } h, *i;
  [[no_unique_address]] struct E { } j;
  struct E2 { } __attribute__((packed)) k;
  struct [[gnu::packed]] E3 { int x; } l __attribute__((aligned(4)));
  [[gnu::aligned(8)]] enum { e1 } m;
};
__attribute__((aligned(16))) struct { int q; } v1, v2 = {1};
[[gnu::aligned(16)]] static struct Y { int q; } v3;
int main() { [[gnu::aligned(16)]] struct { int q; } v4 = {0}; __attribute__((aligned(16))) struct Z { } z1; struct { int r; } z2 __attribute__((aligned(16))), z3; return v4.q; }
