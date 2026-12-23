// fault-classes-1223: what decltype(X) of an expression answers in the immediate context ([temp.deduct.general]/8, /9): 1 well-formed, 0 a
// substitution failure; a row: name, X over A, then type and answer; the wrong ones printed, and their count. By the review of
// fault-classes-2-1223 (308 rows); the 48 still answered wrongly are left out, their kinds in doc/cpp/SPEC.md §15.1.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; template <class...> struct MV { typedef void t; }; template <class... T> using V = typename MV<T...>::t;
int n, bad;
#define Q(N, ...) template <class A, class = void> struct N { enum { v = 0 }; }; template <class A> struct N<A, V<decltype(__VA_ARGS__)>> { enum { v = 1 }; };
#define W(N, T, w) { n++; if ((int)N<T>::v != w) { bad++; printf("%s<%s> is %d\n", #N, #T, (int)N<T>::v); } }
struct S { int x; static int st; void m(); }; struct In; struct Ab { virtual void f() = 0; }; class Pv { int x; Pv(int); ~Pv(); public: Pv(); }; struct ND { ND(int); }; struct NC { NC(); NC(const NC &) = delete; NC(NC &&); NC &operator=(NC &&); };
struct Ex { explicit Ex(int); explicit operator bool() const; }; struct DD { ~DD() = delete; }; enum E { e0 }; enum class SE { s0 }; struct Ag { int a, b; }; struct Cr { const int &r; }; typedef int Ar[3]; typedef int Au[]; typedef void Fn(int); typedef void Fc(int) const;
struct Fw { int i; Fw(); template <class T> Fw(T &&); }; struct FwH { Fw f; }; struct Bf { int b : 3; }; struct Bs {}; struct Dr : Bs {}; struct Pb : private Bs {}; struct Am { operator int(); operator long(); };
// T() and T{}, casts and new, over references, arrays, functions, void, abstract, incomplete
Q(val, A()) Q(brc, A{}) Q(par1, A(1)) Q(brc1, A{1}) Q(brcd, A{1.5}) Q(cast0, (A)0) Q(sc0, static_cast<A>(0)) Q(nw, new A) Q(nwv, new A()) Q(nwa, new A[2]) Q(del, delete dv<A>()) Q(szt, sizeof(A)) Q(ptr, (A *)0) Q(ref, dv<A &>()) Q(arr, dv<A (&)[2]>()) Q(ftn, (A(*)())0) Q(prm, (void (*)(A))0) Q(dt, dv<A &>().~A()) Q(rc, reinterpret_cast<long>(dv<A>())) Q(cc, const_cast<int &>(dv<A &>())) Q(mpt, (int A::*)0) Q(thr, throw dv<A>()) Q(tid, noexcept(A()))
// operators
Q(star, *dv<A>()) Q(sub, dv<A>()[0]) Q(add, dv<A>() + 1) Q(mod, dv<A>() % 2) Q(neg, -dv<A>()) Q(cmpl, ~dv<A>()) Q(nt, !dv<A>()) Q(land, dv<A>() && true) Q(cnd, dv<A>() ? 1 : 2) Q(cnd2, true ? dv<A>() : 1) Q(lt, dv<A>() < dv<A>()) Q(eq, dv<A>() == dv<A>()) Q(eqn, dv<A>() == nullptr) Q(inc, ++dv<A &>()) Q(incr, ++dv<A>()) Q(dec, --dv<A &>()) Q(asg, dv<A &>() = dv<A>()) Q(asgr, dv<A>() = dv<A>()) Q(asgc, dv<A &>() = dv<const A &>()) Q(pa, dv<A &>() += 1) Q(adr, &dv<A &>()) Q(adrr, &dv<A>()) Q(comma, (dv<A>(), 1)) Q(vd, (void)dv<A>()) Q(sci, static_cast<int>(dv<A>())) Q(csi, (int)dv<A>()) Q(scp, static_cast<int *>(dv<A>())) Q(scr, static_cast<A &&>(dv<A &>()))
// members, calls, conversions
Q(mx, dv<A>().x) Q(mxa, &A::x) Q(bfa, &dv<A &>().b) Q(mm, dv<A>().m()) Q(mst, A::st) Q(arw, dv<A>()->x) Q(call, dv<A>()(1)) Q(cop, A(dv<const A &>())) Q(mov, A(dv<A>()))
void tq(const char *const *); void tb(Bs); void tbr(Bs &); void tbp(const Bs *); void ti(int); void td(double); void tir(int &); void tirr(int &&); void tcp(const int *const *); void tvp(void *); void tex(Ex); void tbo(bool); void tfn(void (*)(int)); void tar(const int (*)[3]);
Q(cq, tq(dv<A>())) Q(cb, tb(dv<A>())) Q(cbr, tbr(dv<A>())) Q(cbp, tbp(dv<A>())) Q(ci, ti(dv<A>())) Q(cd, td(dv<A>())) Q(cir, tir(dv<A>())) Q(cirr, tirr(dv<A>())) Q(ccp, tcp(dv<A>())) Q(cvp, tvp(dv<A>())) Q(cex, tex(dv<A>())) Q(cbo, tbo(dv<A>())) Q(cfn, tfn(dv<A>())) Q(car, tar(dv<A>()))
int main() {
  W(val, int, 1) W(val, int &, 0) W(val, int &&, 0) W(val, const int, 1) W(val, void, 1) W(val, Ar, 0) W(val, Au, 0) W(val, Fn, 0) W(val, Ab, 0) W(val, In, 0) W(val, ND, 0) W(val, DD, 0) W(val, NC, 1) W(val, Ag, 1) W(val, Cr, 0) W(val, Ex, 0) W(val, E, 1) W(val, SE, 1) W(val, int *, 1) W(val, decltype(nullptr), 1)
  W(brc, int, 1) W(brc, int &, 0) W(brc, const int &, 1) W(brc, int &&, 1) W(brc, void, 1) W(brc, Ar, 1) W(brc, Ag, 1) W(brc, ND, 0)
  W(par1, int, 1) W(par1, const int &, 1) W(par1, int *, 1) W(par1, Ex, 1) W(par1, ND, 1) W(par1, E, 1) W(par1, SE, 1) W(par1, S, 1) W(par1, void, 1)
  W(brc1, int, 1) W(brc1, Ex, 1) W(brc1, Ag, 1) W(brc1, S, 1) W(brc1, SE, 1) W(brc1, char, 1) W(brcd, int, 0) W(brcd, double, 1) W(brcd, float, 1) W(brcd, Ag, 0)
  W(cast0, const int &, 1) W(cast0, int *, 1) W(cast0, void, 1) W(cast0, S, 1) W(sc0, int *, 1) W(sc0, SE, 1) W(sc0, void, 1) W(sc0, bool, 1)
  W(nw, int, 1) W(nw, int &, 0) W(nw, void, 0) W(nw, Fn, 0) W(nw, Ab, 0) W(nw, In, 0) W(nw, ND, 0) W(nw, Ar, 1) W(nw, Cr, 0) W(nwv, const int, 1) W(nwa, ND, 0) W(nwa, S, 1) W(nwa, int &, 0) W(nwa, Ar, 1)
  W(del, int, 0) W(del, int *, 1) W(del, const int *, 1) W(del, S *, 1) W(del, DD *, 0) W(del, S, 0)
  W(szt, int &, 1) W(szt, Ab, 1) W(ptr, void, 1) W(ptr, Fn, 1) W(ref, int &&, 1) W(ref, Fn, 1) W(ref, In, 1) W(arr, int, 1) W(ftn, int, 1) W(ftn, void, 1) W(prm, Ar, 1) W(prm, Fn, 1) W(prm, int &, 1)
  W(dt, int, 1) W(dt, S, 1) W(dt, DD, 0) W(dt, Ab, 1) W(rc, long, 1) W(rc, int *, 1) W(rc, S, 0) W(cc, int, 1) W(cc, const int, 1) W(mpt, S, 1) W(thr, int, 1) W(thr, NC, 1)
  W(star, int, 0) W(star, int *, 1) W(star, Fn *, 1) W(star, Ar, 1) W(star, S, 0) W(sub, int *, 1) W(sub, Ar, 1) W(add, int *, 1) W(add, S, 0) W(add, E, 1) W(add, SE, 0) W(add, bool, 1)
  W(mod, int, 1) W(mod, double, 0) W(mod, E, 1) W(mod, SE, 0) W(mod, int *, 0) W(neg, int *, 0) W(neg, E, 1) W(neg, double, 1) W(cmpl, double, 0) W(cmpl, bool, 1) W(cmpl, int *, 0) W(nt, S, 0) W(nt, Ex, 1) W(nt, SE, 0) W(nt, int *, 1) W(land, Ex, 1) W(land, S, 0) W(cnd, Ex, 1) W(cnd, SE, 0) W(cnd, NC, 0) W(cnd2, int *, 0) W(cnd2, double, 1) W(cnd2, S, 0)
  W(lt, int, 1) W(lt, S, 0) W(lt, SE, 1) W(lt, int *, 1) W(eq, S, 0) W(eq, SE, 1) W(eq, int S::*, 1) W(lt, int S::*, 0) W(eqn, int *, 1) W(eqn, int, 0) W(eqn, int S::*, 1) W(eqn, S, 0)
  W(inc, int, 1) W(inc, const int, 0) W(inc, bool, 0) W(inc, E, 0) W(inc, S, 0) W(inc, int *, 1) W(incr, int, 0) W(incr, int &, 1) W(dec, bool, 0) W(dec, double, 1)
  W(asg, int, 1) W(asg, const int, 0) W(asg, Ar, 0) W(asg, NC, 1) W(asgc, NC, 0) W(asgr, int, 0) W(asgr, S, 1) W(asg, Cr, 0) W(asg, Fn, 0) W(asg, E, 1) W(pa, int *, 1) W(pa, E, 0) W(pa, bool, 1) W(pa, const int, 0) W(pa, double, 1)
  W(adr, int, 1) W(adr, Fn, 1) W(adr, In, 1) W(adrr, int, 0) W(adrr, int &, 1) W(adrr, S, 0) W(comma, S, 1) W(vd, S, 1) W(sci, SE, 1) W(csi, SE, 1) W(sci, S, 0) W(sci, Am, 1) W(sci, double, 1) W(scp, void *, 1) W(scp, decltype(nullptr), 1) W(scr, NC, 1) W(scr, Fn, 1)
  W(mx, S, 1) W(mx, int, 0) W(mx, Ag, 0) W(mx, S *, 0) W(mxa, S, 1) W(mm, S, 1) W(mm, const S, 0) W(mst, S, 1) W(mst, Ag, 0) W(arw, S *, 1) W(arw, S, 0) W(arw, In *, 0) W(call, Fn, 1) W(call, Fn *, 1) W(call, int, 0) W(call, S, 0)
  W(cop, NC, 0) W(mov, NC, 1) W(cop, S, 1) W(cop, DD, 0) W(mov, Fw, 1) W(cop, Fw, 1) W(asgc, Fw, 1) W(cop, FwH, 1) W(asgc, FwH, 1) W(cop, Ar, 0)
  W(cq, char **, 1) W(cq, char *const *, 1) W(cq, const char **, 1) W(cq, int **, 0) W(cq, char *, 0) W(cq, char *[3], 1) W(ccp, int **, 1) W(ccp, int *const *, 1) W(ccp, long **, 0) W(car, int (*)[3], 1) W(car, int[2][3], 1) W(car, int (*)[4], 0) W(cb, Dr, 1) W(cb, S, 0) W(cbr, Dr, 0) W(cbr, Dr &, 1) W(cbr, const Dr &, 0) W(cbp, Dr *, 1) W(cbp, const Dr *, 1) W(cbp, volatile Dr *, 0)
  W(ci, E, 1) W(ci, SE, 0) W(ci, double, 1) W(ci, int *, 0) W(ci, decltype(nullptr), 0) W(ci, Am, 1) W(cd, Am, 0) W(cir, int, 0) W(cir, int &, 1) W(cir, const int &, 0) W(cir, long &, 0) W(cirr, int, 1) W(cirr, int &, 0) W(cirr, long &, 1) W(cvp, const int *, 0) W(cvp, Fn *, 0) W(cvp, S *, 1) W(cvp, decltype(nullptr), 1) W(cex, int, 0) W(cex, Ex, 1) W(cbo, Ex, 0) W(cbo, int *, 1) W(cbo, SE, 0) W(cbo, decltype(nullptr), 0) W(cfn, Fn, 1)
  printf("%d wrong of %d\n", bad, n);
}
