// cpp-small-1224: a temporary bound to a reference member lives with an aggregate initialized by braces, to the end of the statement with
// one initialized by a parenthesized list, the braces within it too ([class.temporary]/6)
extern "C" int printf(const char *, ...);
struct D0 { int v; ~D0() { printf("~%d ", v); } };
struct RR { D0 &&d; int q; }; struct CR { const D0 &d; int q; }; struct W { RR r; int z; }; struct U { D0 d; int q; };
int main() {
  { RR a(D0{1}, 6); printf("a%d ", a.q); }
  { RR a{D0{2}, 6}; printf("b%d ", a.q); }
  { CR a(D0{3}, 6); printf("c%d ", a.q); }
  { W w({D0{4}, 1}, 2); printf("d%d ", w.z); }
  { W w{{D0{5}, 1}, 2}; printf("e%d ", w.z); }
  { U u(D0{6}, 2); printf("f%d ", u.q); }
  { RR a = RR(D0{7}, 6); printf("g%d ", a.q); }
  { const RR &a = RR(D0{8}, 6); printf("h%d ", a.q); }
  { const RR &a = RR{D0{9}, 6}; printf("i%d ", a.q); }
  { RR *p = new RR(D0{10}, 6); printf("j%d ", p->q); delete p; }
  printf("\n");
}
