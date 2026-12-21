// std: gnu++20
// after-tag 222/233 (g++.dg/cpp2a/paren-init38.C, PR c++/116424): sema's aggregate check asked whether `a | a` is a scalar by a
// set's lookup, which hashed [:class v], and the class's entity graph is cyclic (operator| names v): the hash never ended,
// a stack overflow that ended the process (queue 771's cure, not on this base)
struct dd {
  char *ptr;
  dd() : ptr(nullptr) {}
  dd(dd &&s) : ptr(s.ptr) {}
};
struct v {
  dd n{};
  int f = -1;
  v operator|(const v &other) const { return v{}; }
};
struct cc : v {};
static const cc a;
static const cc c2{a | a};
int main() { return c2.f + 1; }
