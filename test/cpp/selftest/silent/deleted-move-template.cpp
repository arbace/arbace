// A member whose copy is declared beside `template <class T> Tt(T &&) = delete;` alone: the template is the better match for the owner's move, so the
// implicit move is deleted and ignored, and the copy taken ([class.copy.ctor]/10-11, [class.copy.assign]/7); a58e's, cpp-implicit-move-1224.
extern "C" int printf(const char *, ...); template <class T> constexpr T &&mv(T &x) { return static_cast<T &&>(x); }
struct M { int v = 1; M() = default; M(const M &o) : v(o.v) { printf("mc "); } M(M &&o) : v(o.v) { printf("mm "); } M &operator=(const M &) { printf("m= "); return *this; } M &operator=(M &&) { printf("m=m "); return *this; } };
struct Tt { int v = 2; Tt() = default; Tt(const Tt &) = default; Tt &operator=(const Tt &) = default; template <class T> Tt(T &&) = delete; template <class T> Tt &operator=(T &&) = delete; };
struct A4 { Tt t; M m; }; struct B4 : Tt { M m; }; struct C4 { Tt t[2]; M m; }; struct D4 { A4 a; }; struct R4 { Tt t; }; int f(R4 r) { return r.t.v; }
int main() { A4 a; A4 b(mv(a)); a = mv(b); B4 c; B4 d(mv(c)); c = mv(d); C4 e; C4 g(mv(e)); D4 h; D4 i(mv(h)); h = mv(i); R4 r; printf("%d\n", f(r)); }
