// cpp-implicit-copies-2-1224 (a58e's reading): a private defaulted destructor of a member or base leaves a class trivial, and a by-value parameter's or a
// temporary's is asked for (g++ 15.2's output; clang++ 23 calls Ra and Rd trivial, whose default constructor is deleted for a member's)
extern "C" int printf(const char *, ...);
class PD { ~PD() = default; }; class PU { ~PU() { } }; struct R5 { PD r; }; struct R7 : PD { }; struct R9 { PD r[2]; int k; }; struct Ra { R5 r; }; struct Rb { PU r; }; struct Rc { PD r; int k = 1; }; struct Dd { ~Dd() = delete; }; struct Rd { Dd d; }; struct Ok { ~Ok() { } }; struct HP { PD p; }; class Fr { ~Fr() = default; friend int main(); };
#define X(T) printf(#T " %d%d%d%d %d%d\n", __is_trivial(T), __is_pod(T), __is_trivially_copyable(T), __has_trivial_destructor(T), __is_constructible(T), __is_constructible(T, const T &));
template <class T> concept V = requires(T &t, void (*g)(T)) { g(t); }; template <class T> int bv(T); template <class T> concept W = requires(T &t) { bv(t); }; template <class T> concept N = requires(T &t) { new T(t); }; template <class T> concept K = requires(T &t, void (*g)(const T &)) { g(t); }; template <class T> concept B = requires { T(); }; template <class T> concept F = requires(T (*f)(), int (*g)(T)) { g(f()); };
struct M { template <class T> void m(T); }; template <class T> concept E = requires(M &m, T &t) { m.m(t); };
#define Y(T) printf(#T " %d%d%d%d%d%d%d\n", V<T>, W<T>, N<T>, K<T>, B<T>, F<T>, E<T>);
int main() { X(PD) X(PU) X(R5) X(R7) X(R9) X(Ra) X(Rb) X(Rc) X(Rd) Y(PD) Y(PU) Y(Dd) Y(Rd) Y(Ok) Y(HP) Y(int) }
