// cpp-implicit-copies-2-1224: a requirement's class prvalue is destroyed at the expression's end: a private or deleted destructor is a no
extern "C" int printf(const char *, ...);
class Pd { int a; ~Pd() = default; public: template <class T> static constexpr bool in = requires(T &t) { T(t); }; friend struct Fd; }; struct Fd { template <class T> static constexpr bool in = requires(T &t) { T(t); }; };
struct Dd { ~Dd() = delete; }; struct Gd { Dd d; }; Dd fd(); struct Ok { ~Ok() { } }; Ok fo(); struct Pt { protected: ~Pt() = default; };
template <class T> concept C = requires(T &t) { T(t); }; template <class T> concept N = requires { new T; }; template <class T> concept R = requires(T (*f)()) { f(); }; template <class T> concept Rf = requires(T &t) { t; static_cast<T &>(t); };
int main() { printf("%d%d%d %d%d%d %d%d%d%d %d%d%d%d\n", C<Pd>, Pd::in<Pd>, Fd::in<Pd>, C<Dd>, C<Gd>, C<Ok>, R<Pd>, R<Dd>, R<Ok>, R<Pt>, Rf<Pd>, Rf<Dd>, N<Dd>, N<Ok>); }
