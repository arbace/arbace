// cpp-implicit-three-1225: the new virtual functions' slots in the order of their declaration, `virtual` written or not, the implicit ones last: the copy assignment,
// the move assignment, the destructor (the Itanium C++ ABI, 2.5.2): clang++ 23's output, g++ 15.2 puts the implicit assignments first; a pointer to a virtual member function is 1 + 8 times its slot
extern "C" int printf(const char *, ...);
template <class M> long slot(M m) { long v[2]; __builtin_memcpy(v, &m, sizeof v); return v[0] & 1 ? v[0] / 8 : -1; }
struct Z { virtual int z() { return 1; } virtual int y() { return 2; } };
struct F; struct Q; struct R; struct S;
struct B1 { virtual void a() {} virtual void b() {} virtual int c() { return 3; } };
struct F : Z, B1 { void b(); virtual void n(); void a(); virtual void o(); int c() { return 4; } }; void F::b() {} void F::n() {} void F::a() {} void F::o() {}
struct B2 { virtual B2 &operator=(const Q &) { printf("B2's "); return *this; } virtual B2 &operator=(Q &&) { printf("B2's move "); return *this; } virtual ~B2() {} virtual int c() { return 5; } B2 &operator=(const B2 &) = default; };
struct Q : Z, B2 { int q = 6; virtual void n(); int c() { return 7; } }; void Q::n() {}
struct Dn : Q { virtual void after(); }; void Dn::after() {}
struct R : Z, B2 { ~R(); int c() { return 8; } virtual void n(); }; R::~R() {} void R::n() {}
struct Dr : R { virtual void after(); }; void Dr::after() {}
int main() {
  printf("%ld %ld %ld %ld %ld\n", slot(&F::a), slot(&F::b), slot(&F::c), slot(&F::n), slot(&F::o));
  printf("%ld %ld %ld %ld\n", slot(&Q::n), slot(&Q::c), slot(static_cast<Q &(Q::*)(const Q &)>(&Q::operator=)), slot(static_cast<Q &(Q::*)(Q &&)>(&Q::operator=)));
  printf("%ld %ld %ld %ld\n", slot(&Dn::after), slot(&R::c), slot(&R::n), slot(&Dr::after));
  Q a, b; b.q = 9; B2 &r = a; r = b; printf("%d ", a.q); b.q = 10; r = static_cast<Q &&>(b); printf("%d %d\n", a.q, r.c());
}
