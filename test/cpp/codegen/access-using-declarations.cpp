// cpp-diff-3-1223: a member that a using-declaration names has the using-declaration's access in its class ([namespace.udecl]/19): data members,
// static ones, enumerators, functions and types, asked by a requirement (a32a's q2/acc and q3/us1).
extern "C" int printf(const char *, ...);
template <class T> constexpr bool q = requires (T t) { t.q; }; template <class T> constexpr bool r = requires (T t) { t.r; };
  template <class T> constexpr bool x = requires (T t) { t.x; }; template <class T> constexpr bool ff = requires (T t) { t.f(); };
  template <class T> constexpr bool ty = requires { typename T::t; }; template <class T> constexpr bool st = requires { T::s; };
  template <class T> constexpr bool en = requires { T::e; }; template <class T> constexpr bool sf = requires { T::g(); };
  template <class T> constexpr bool op = requires (T t) { t + 1; }; template <class T> constexpr bool cv = requires (T t) { (int)t; };
  template <class T> constexpr bool as = requires (T t) { t = t; }; template <class T> constexpr bool nw = requires { new T; };
  template <class T> constexpr bool cp = requires (T &t) { T(t); }; template <class T> constexpr bool mp = requires { &T::x; };
  template <class T> constexpr bool in = requires (T t) { t.f(1); };
struct U { protected: int q = 1; void f(int) {} public: int r = 2; typedef int t; static int s; static int g() { return 1; } void f() {}
  enum { e }; };
struct A1 : private U { using U::r; using U::t; using U::s; using U::g; using U::f; using U::e; }; struct A2 : public U { using U::q; };
  struct A3 : A2 { }; struct A4 : private U { public: using U::r; }; struct A5 : U { private: using U::r; using U::g; };
  struct A6 : protected U { using U::q; }; struct A7 : A6 {}; class A8 : public U {}; class A9 : U {}; struct B0 : A9 {};
struct Pr { private: int x = 1; int f() { return 2; } typedef int t; static int s; enum { e }; static int g() { return 1; }
  int operator+(int) { return 1; } operator int() { return 1; } Pr &operator=(const Pr &) = default; public: Pr() {} Pr(const Pr &) {} };
struct Pc { Pc() {} private: Pc(const Pc &) {} void f(int) {} public: void f() {} int f(char *) { return 1; } };
  struct Pn { private: void *operator new(unsigned long); public: int x; }; struct Fr1 { private: int x = 1; friend struct Zz; };
  struct Fr2 { private: int x = 1; template <class T> friend int tf(T &); }; struct Fr3 { private: int x = 1;
  public: template <class T> static constexpr bool own = requires (T t) { t.x; }; }; struct Fr4 { private: int x = 1;
  public: int own() { return requires (Fr4 t) { t.x; }; } }; struct Fr5 { private: int x = 1; friend int fff(Fr5 &); };
template <class T> concept Hr = requires (T t) { t.r; }; template <Hr T> int pick(T) { return 1; } int pick(...) { return 2; }
struct An { protected: union { int r; float g; }; int q; }; struct Ao : An { using An::r; }; struct Ap { union { int r; float g; }; };
struct Aq : private Ap { using Ap::r; }; struct Ar { private: union { int r; }; public: union { int q; }; };
struct As : An { private: using An::r; }; struct At : private Ap {};
struct Au { protected: struct { int r; }; }; struct Av : Au { using Au::r; };
int main() {
  printf("%d %d %d %d %d %d %d %d %d\n", (int)r<Ao>, (int)r<An>, (int)q<Ao>, (int)r<Aq>, (int)r<Ar>, (int)q<Ar>, (int)r<Ap>, (int)r<As>,
    (int)r<At>); Aq aq; aq.r = 3; printf("%d %d %d\n", aq.r, (int)r<Au>, (int)r<Av>);
  printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", (int)r<A1>, (int)q<A1>, (int)ty<A1>, (int)st<A1>, (int)sf<A1>, (int)ff<A1>,
  (int)en<A1>, (int)q<A2>, (int)r<A2>, (int)q<A3>, (int)r<A4>, (int)q<A4>);
  printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", (int)r<A5>, (int)sf<A5>, (int)q<A6>, (int)r<A6>, (int)q<A7>, (int)r<A7>, (int)r<A8>,
  (int)q<A8>, (int)r<A9>, (int)r<B0>, (int)sf<A8>, (int)ty<A8>);
  printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", (int)ty<A9>, (int)st<A9>, (int)ff<A9>, (int)ff<A8>, (int)in<A8>, (int)x<Pr>,
  (int)ff<Pr>, (int)ty<Pr>, (int)st<Pr>, (int)en<Pr>, (int)sf<Pr>, (int)op<Pr>);
  printf("%d %d %d %d %d %d %d %d %d %d %d\n", (int)cv<Pr>, (int)as<Pr>, (int)nw<Pr>, (int)cp<Pr>, (int)mp<Pr>, (int)cp<Pc>, (int)ff<Pc>,
  (int)in<Pc>, (int)x<Fr1>, (int)x<Fr3>, (int)x<Fr4>);
  printf("%d\n", (int)Fr3::own<Fr3>);
  Fr4 a; printf("%d %d %d\n", (int)a.own(), pick(A1()), pick(A5())); }
