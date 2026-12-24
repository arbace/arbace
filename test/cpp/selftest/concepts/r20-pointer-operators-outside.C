// cpp-requires-ptr-1224: outside a requirement, ?: of two pointers with no composite pointer type ([expr.cond]/7.3 with
// [expr.type]/4) and the difference of pointers to different types ([expr.add]/2.2): g++ 15.2's and clang 23's errors
struct Base {}; struct Derived : Base {}; struct Other {};
int main() {
  int *ip = 0; long *lp = 0; Base *bp = 0; Derived *dp = 0; Other *op = 0; const int *cp = 0; bool b = true;
  auto x = b ? ip : lp;  // { dg-error "distinct pointer types" }
  auto y = b ? bp : op;  // { dg-error "distinct pointer types" }
  auto z = b ? bp : dp;
  auto w = b ? ip : cp;
  long d1 = ip - lp;     // { dg-error "invalid operands" }
  long d2 = bp - dp;     // { dg-error "invalid operands" }
  long d3 = ip - cp;
  (void)x; (void)y; (void)z; (void)w; (void)d1; (void)d2; (void)d3;
  return 0;
}
