// cpp-packed-ref-1224: the implicit copy and move of a class holding a packed array of a class with a copy or move constructor
// of its own, which g++ 15.2 takes: an array member is copied or moved element by element through pointers (cp/init.cc's
// build_vec_init), each element bound directly (a99929's w04 and c10 at 172ecd39e1, refused there "cannot bind packed field to
// 'const CO&'", "to 'NT&&'"; w04's 3 g++'s, the others by hand)
extern "C" int printf(const char *, ...); void p(int x) { printf("%d\n", x); } template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
#define PK __attribute__((packed, aligned(4)))
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x + 1) {} NT(NT &&o) : x(o.x + 10) {} NT &operator=(const NT &o) { x = o.x + 100; return *this; } NT &operator=(NT &&o) { x = o.x + 1000; return *this; } ~NT() {} };
struct CO { int x; CO(int i) : x(i) {} CO(const CO &o) : x(o.x + 1) {} };
struct R { char c; PK CO n[2]; R() : c(1), n{1, 2} {} };
struct RN { char c; PK NT n[2]; RN() : c(1), n{1, 2} {} };
int main() {
  R a; R b = a; p(b.n[1].x);
  RN c; RN d = mv(c); p(d.n[1].x); c = d; p(c.n[0].x); RN e; e = mv(d); p(e.n[1].x);
}
