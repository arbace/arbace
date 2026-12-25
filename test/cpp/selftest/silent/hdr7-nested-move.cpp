// cpp-headers-7-1224, a control: a move-only init-capture moved on into a nested lambda's own init-capture, whose initializer is
// the enclosing lambda's (its member named there, no capture of it): taken before this branch too, and after it.
extern "C" int printf(const char *, ...);
struct U { int *p; U(int *q) : p(q) {} U(U &&o) : p(o.p) { o.p = nullptr; } U(const U &) = delete; };
int main() {
  int v = 7;
  auto f = [u = U(&v)]() mutable { return [w = static_cast<U &&>(u)] { return *w.p; }() + (u.p == nullptr); };
  printf("%d move\n", f());
}
