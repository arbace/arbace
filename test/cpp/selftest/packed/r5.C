#define PK __attribute__((packed))
struct NT { int v; NT(); NT(const NT &); }; struct Q { int a; }; struct D : Q { int d; }; struct TD { int v; ~TD(); }; struct TM { TD d; };
struct MO { int v; MO(MO &&) = default; MO(const MO &) = delete; MO(); };
struct A { char c; NT n PK; Q q PK; D d PK; TD t PK; TM u PK; MO o PK; int i PK; A(); };
void t2(const TD &);
void f(A &a) {
static_cast<Q &>(a.q);
Q &r1 = static_cast<Q &>(a.q);
const Q &r2 = static_cast<const Q &>(a.q);
Q &r3 = static_cast<Q &>(a.d);  // { dg-error "cannot bind packed field" }
Q &&r4 = static_cast<Q &&>(a.q);
const NT &r5 = static_cast<const NT &>(a.n);
NT &r6 = static_cast<NT &>(a.n);
D &r7 = static_cast<D &>(a.d);
Q &&r8 = static_cast<Q &&>(a.d);
const Q &r9 = static_cast<const Q &>(a.d);
const TD &r10 = a.t;
t2(a.t);
const TM &r11 = a.u;
const MO &r12 = a.o;
static_cast<int &>(a.i);  // { dg-error "cannot bind packed field" }
Q &r13 = a.d;  // { dg-error "cannot bind packed field" }
const Q &r14 = a.d;
const NT &r15 = a.n;  // { dg-error "cannot bind packed field" }
}
// cpp-packed-ref-1224: a99929's second reading of 189209c562 (its chk/k3.C and the coordinator's account of g++ 15.2 at its pin):
// a static_cast of a packed field of class type to its own class, or to an rvalue reference to its base, binds the field; to an
// lvalue reference to its base as a declaration does; a class copied trivially binds a temporary whatever its destructor, and so
// does one whose copy constructor is deleted and move constructor trivial; each line g++ refuses marked
