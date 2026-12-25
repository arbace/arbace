// cpp-owed-3-1225: dynamic_cast's hint, the Itanium C++ ABI's 2.9.7: a private or a protected base is no way down, [expr.dynamic.cast]/8: the offset
// of one had been given, and the cast answered the pointer for the compilers' null.
#include <typeinfo>
extern "C" int printf(const char *, ...);
struct A { virtual ~A() {} int a = 1; }; struct A1 : A { int k = 2; }; struct Z { virtual void z() {} int zz = 3; };
struct Pv : private A { static A &up(Pv &p) { return p; } }; struct Q2 : protected A { static A &up(Q2 &p) { return p; } }; struct Pb : A {}; struct Mi : private A1 { static A &up(Mi &p) { return p; } }; struct Oz : Z, A {};
struct Prot : protected A1 { static A &up(Prot &p) { return p; } }; struct PubPrv : Pb, private A1 { static A &one(PubPrv &p) { return static_cast<Pb &>(p); } static A &two(PubPrv &p) { return static_cast<A1 &>(p); } };
struct PrvPub : private Z, private A1, public Pb { static A &one(PrvPub &p) { return static_cast<Pb &>(p); } static A &two(PrvPub &p) { return static_cast<A1 &>(p); } };
struct Tw : Pb, A1 {}; struct Vp : virtual A {}; struct Vq : virtual private A { static A &up(Vq &p) { return p; } }; struct Vm : virtual private Z, A {}; struct Vd : Vp, A1 { static A &one(Vd &p) { return static_cast<Vp &>(p); } static A &two(Vd &p) { return static_cast<A1 &>(p); } };
struct Vx : private Vp { static A &up(Vx &p) { return p; } }; struct Ba : virtual A {}; struct Bb : virtual private A {}; struct Di : Bb, Ba {};
struct Sib : Z, private A { static A &up(Sib &p) { return p; } }; struct Most : Pv, Z { static ::A &up(Most &p) { return Pv::up(p); } }; struct Pub2 : Pv { int q = 4; };
template <class T> int ptr(A &a, T *want) { T *p = dynamic_cast<T *>(&a); return p == nullptr ? 0 : p == want ? 1 : 2; }
template <class T> int ref(A &a) { try { T &r = dynamic_cast<T &>(a); return &r != nullptr; } catch (const std::bad_cast &) { return 7; } }
#define SHOW(T, x) printf("%s %d %d\n", #T, ptr<T>(x, &o##T), ref<T>(x))
int main() {
  Pv oPv; SHOW(Pv, Pv::up(oPv)); Q2 oQ2; SHOW(Q2, Q2::up(oQ2)); Pb oPb; SHOW(Pb, oPb); Mi oMi; SHOW(Mi, Mi::up(oMi)); Oz oOz; SHOW(Oz, oOz); Prot oProt; SHOW(Prot, Prot::up(oProt));
  PubPrv oPubPrv; SHOW(PubPrv, PubPrv::one(oPubPrv)); SHOW(PubPrv, PubPrv::two(oPubPrv)); PrvPub oPrvPub; SHOW(PrvPub, PrvPub::one(oPrvPub)); SHOW(PrvPub, PrvPub::two(oPrvPub));
  Tw oTw; SHOW(Tw, static_cast<Pb &>(oTw)); SHOW(Tw, static_cast<A1 &>(oTw)); Vp oVp; SHOW(Vp, oVp); Vq oVq; SHOW(Vq, Vq::up(oVq)); Vm oVm; SHOW(Vm, oVm); Vd oVd; SHOW(Vd, Vd::one(oVd)); SHOW(Vd, Vd::two(oVd)); Vx oVx; SHOW(Vx, Vx::up(oVx)); Di oDi; SHOW(Di, static_cast<Ba &>(oDi));
  Sib oSib; printf("%d %d\n", dynamic_cast<Z *>(&Sib::up(oSib)) == nullptr, dynamic_cast<A *>(static_cast<Z *>(&oSib)) == nullptr); Most oMost; printf("%d %d %d\n", dynamic_cast<Z *>(&Most::up(oMost)) == nullptr, dynamic_cast<Pv *>(&Most::up(oMost)) == nullptr, dynamic_cast<Most *>(&Most::up(oMost)) == nullptr);
  Pub2 oPub2; SHOW(Pub2, Pv::up(oPub2)); Pv oPv2; (void)oPv2; A1 plain; printf("%d %d\n", dynamic_cast<Mi *>(static_cast<A *>(&plain)) == nullptr, dynamic_cast<A1 *>(&Mi::up(oMi)) == &static_cast<A1 &>((A1 &)oMi)); printf("%d\n", dynamic_cast<void *>(&Pv::up(oPv)) == (void *)&oPv);
}
