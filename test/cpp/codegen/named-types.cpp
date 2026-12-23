// fault-classes-1223: a requirement or a decltype that only names a reference or a pointer to a type makes and destroys no object of it: a
// cast to T &, const T &, T && of an abstract class, of one whose destructor is deleted and of an incomplete one is well-formed (each had
// been ill-formed, and the program took the other branch), and so is `new T (t)`, whose object nobody destroys there. The rows where an
// object is made (S) stay ill-formed. g++ 15.2 and clang++ 23.1.5 agree on every row.
extern "C" int printf(const char *, ...);
struct Ab { virtual int f() = 0; virtual ~Ab() {} }; struct D : Ab { int f() override { return 1; } };
struct ND { int v; ~ND() = delete; }; struct NC { int v; NC(int); NC(const NC &); ~NC() = delete; }; struct HN { ND n; }; struct Fwd; struct OK { int v; };
template <class A> A &lv(); template <class A> A &&xv(); template <class A> A *ptr(); template <class A> A mk();
template <class A> void byl(A &); template <class A> void byc(const A &); template <class A> void byx(A &&); template <class A> void byp(A *);
template <class A> using Fr = A &(*)(); template <class A> using LR = A &; template <class A> using RR = A &&; template <class A> using CR = const A &; template <class A> using PT = A *;
#define Q(NAME, E) template <class A> constexpr bool NAME = requires(A &a, A *p, bool b, Fr<A> fr) { E; };
#define T(NAME, E) template <class A, class = decltype(E)> constexpr int NAME##_(int) { return 1; } template <class A> constexpr int NAME##_(long) { return 0; } template <class A> constexpr int NAME = NAME##_<A>(0);
Q(a1, static_cast<const A &>(a)) Q(a2, static_cast<A &>(a)) Q(a3, static_cast<A &&>(a)) Q(a4, (A &)a) Q(a5, (const A &)a) Q(a6, LR<A>(a)) Q(a7, CR<A>(a)) Q(a8, RR<A>(xv<A>())) Q(a9, static_cast<RR<A>>(a))
Q(b1, byl<A>(a)) Q(b2, byc<A>(a)) Q(b3, byx<A>(xv<A>())) Q(b4, byp<A>(p)) Q(b5, fr()) Q(b6, b ? a : a) Q(b7, *p) Q(b8, (0, a)) Q(b9, static_cast<void>(a))
Q(c1, static_cast<A *>(static_cast<void *>(p))) Q(c2, new PT<A>(p)) Q(c3, delete ptr<A *>()) Q(c4, PT<A>()) Q(c5, PT<A>{}) Q(c6, PT<A>(p)) Q(c7, b ? p : nullptr) Q(c8, reinterpret_cast<A &>(b)) Q(c9, const_cast<const A &>(a))
T(e1, static_cast<const A &>(lv<A>())) T(e2, static_cast<A &&>(lv<A>())) T(e3, (A &)lv<A>()) T(e4, LR<A>(lv<A>())) T(e5, true ? lv<A>() : lv<A>()) T(e6, *ptr<A>()) T(e7, byl<A>(lv<A>())) T(e8, (0, lv<A>())) T(e9, mk<PT<A>>())
Q(s1, static_cast<A>(a)) Q(s2, (A)a) Q(s3, A(a)) Q(s4, A(xv<A>())) Q(s5, new A(a)) Q(s6, new A(static_cast<A &&>(a))) Q(s7, delete p) Q(s8, new A) Q(s9, new A(A(a)))
#define R9(X, A) printf("%d%d%d%d%d%d%d%d%d ", (int)X##1<A>, (int)X##2<A>, (int)X##3<A>, (int)X##4<A>, (int)X##5<A>, (int)X##6<A>, (int)X##7<A>, (int)X##8<A>, (int)X##9<A>);
#define P(A) R9(a, A) R9(b, A) R9(c, A) R9(e, A) R9(s, A) printf(#A "\n");
int fn(int); using FN = int (&)(int); using RA = int (&)[3];
template <class X> constexpr bool fc = requires(X x) { X(x); }; template <class X> constexpr bool fs = requires(X x) { static_cast<X>(x); };
template <class T, class B> concept Up = requires(T &t) { { static_cast<B &>(t).f() }; }; template <class T, class B> concept Der = requires(T t) { static_cast<const B &>(t); };
template <class T> int pick(T &t) { if constexpr (Up<T, Ab>) return static_cast<Ab &>(t).f(); else return 0; }
template <class T> auto up(T &t, int) -> decltype(static_cast<Ab &>(t).f()) { return 2; } template <class T> int up(T &, long) { return 0; }
int main() {
  P(OK) P(Ab) P(ND) P(NC) P(HN) P(Fwd) P(int)
  D d; printf("%d%d%d%d %d%d %d %d\n", fc<RA>, fs<RA>, fc<FN>, fs<FN>, (int)Up<D, Ab>, (int)Der<D, Ab>, pick(d), up(d, 0));
}
