// cpp-implicit-copies-2-1224 (a58e's reading of cpp-implicit-copies-1224): what the traits and a requirement answer of a private or protected
// copy, move, assignment or destructor, a member's, and of a constructor template that takes the class (g++ 15.2's and clang++ 23's output)
extern "C" int printf(const char *, ...);
struct Pr { int a; Pr() = default; private: Pr(const Pr &) = default; friend struct Fr; };
struct HP { Pr p; int k; }; struct Fr { Pr p; }; struct BP : Pr { }; struct AP { Pr p[2]; };
struct Tm { int a; Tm() = default; template <class T> Tm(T &&) { } };
struct Tc { int a; Tc() = default; template <class T> Tc(const T &) { } };
struct Np { int a; Np() = default; private: Np(const Np &); }; struct HN { Np n; };
struct Pm { int a; Pm() = default; Pm(const Pm &) = default; private: Pm(Pm &&) = default; }; struct HM { Pm m; };
struct Pa { int a; private: Pa &operator=(const Pa &) = default; }; struct HA { Pa a; };
struct Pd { int a; private: ~Pd() = default; }; struct HD { Pd d; };
struct Pt { int a; Pt() = default; protected: Pt(const Pt &) = default; }; struct BT : Pt { }; struct HT { Pt t; };
class Out { struct In { int a; In() = default; private: In(const In &) = default; friend class Out; }; In i; public: Out() = default; };
struct Two { int a; Two() = default; Two(const Two &) = default; private: Two(Two &) = default; }; struct H2 { Two t; };
struct Cd { int a; Cd(int x = 0) : a(x) {} Cd(const Cd &) = delete; Cd(Cd &&) = default; }; struct H6 { Cd c; int k; }; struct H7 : Cd { int k; }; struct H8 { Cd c[2]; };
template <class T> concept Copies = requires(T &t) { T(t); }; template <class T> concept Moves = requires(T &t) { T(static_cast<T &&>(t)); };
#define Q(T) printf(#T " %d%d%d%d%d%d %d%d%d%d %d%d%d %d%d\n", __is_constructible(T, const T &), __is_constructible(T, T &), __is_constructible(T, T), __is_trivially_constructible(T, const T &), __is_trivially_constructible(T, T &), __is_trivially_constructible(T, T), \
  __is_assignable(T &, const T &), __is_assignable(T &, T), __is_trivially_assignable(T &, const T &), __is_trivially_assignable(T &, T), __is_constructible(T), __is_trivially_copyable(T), __is_nothrow_constructible(T, const T &), Copies<T>, Moves<T>)
H6 mk(int x) { H6 h{Cd(x), x + 1}; return h; } int take(H6 h) { return h.c.a * 10 + h.k; } H7 mk7(int x) { H7 h{x, 4}; return h; } int take7(H7 h) { return h.a * 10 + h.k; }
int main() { Q(Pr); Q(HP); Q(Fr); Q(BP); Q(AP); Q(Tm); Q(Tc); Q(Np); Q(HN); Q(Pm); Q(HM); Q(Pa); Q(HA); Q(Pd); Q(HD); Q(Pt); Q(BT); Q(HT); Q(Out); Q(Two); Q(H2); Q(Cd); Q(H6); Q(H7); Q(H8);
  printf("%d %d\n", take(mk(3)), take7(mk7(5))); }
