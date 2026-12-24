// cpp-inline-vars-1224: an inline variable whose initializer runs, or whose destructor does, is defined though nothing names it, a registration's idiom
// (`static inline Reg r{"A"};` had not run at all); a template's member is not, unless used or explicitly specialized; one written as constants stays out. And
// the definitions' order is theirs, not the class's declarations' ([basic.start.dynamic]/3). g++'s output; clang runs the inline ones ahead, as it may.
extern "C" int printf(const char *, ...);
struct Reg { static inline Reg *head = nullptr; Reg *next; const char *n; Reg(const char *s) : next(head), n(s) { head = this; printf("reg %s\n", s); } };
struct G { int k; G() : k(0) { printf("make\n"); } G(int i) : k(i) { printf("make %d\n", i); } ~G() { printf("drop %d\n", k); } };
int say(int x) { printf("say %d\n", x); return x; } int quiet(int x) { return x; }
struct A { static inline Reg r{"A"}; static inline int s = say(1), pure = 3; struct In { static inline const Reg r{"In"}; }; };
inline Reg c{"c"}; inline G ga[2] = {{1}, {2}}; namespace { inline G anon{3}; } inline const G &ref = G(4); inline auto l = [](int x) { return say(x); }(2);
template <class T> struct TT { static inline Reg r{"TT"}; static inline int g = quiet(5); static inline G u{5}; struct I { static inline G h{6}; }; static G o; }; template <class T> G TT<T>::o{7}; TT<int> ti; TT<int>::I tj;
template <> struct TT<char> { static inline Reg r{"TT<char>"}; }; template <class T> int v = say(8); template <> int v<char> = say(9); template <> inline int v<long> = say(10); template <class T> inline G w{11};
struct CG { int k; constexpr CG(int i) : k(i) {} ~CG() { printf("cdrop %d\n", k); } }; inline CG cg{12}; struct Q { int a, b = say(13); }; inline Q q;
struct S { static int a, b; static G g, h; static inline int e = say(14); static int d; }; int S::b = say(15); G S::h; int S::a = say(16); G S::g{17}; int S::d = S::a + say(18);
template <class T> struct U { static int g, h; }; template <class T> int U<T>::g = say(19); template <> int U<long>::h = say(20); int m = say(21); template <> int U<long>::g = say(22);
inline thread_local int t1 = say(23); struct T { static inline thread_local int t2 = say(24); }; thread_local int t3 = say(25); inline thread_local int t4 = 5;
int main() { printf("main %d %d %d\n", S::a, S::b, S::d); for (Reg *p = Reg::head; p; p = p->next) printf("%s ", p->n); printf("\n"); printf("%d\n", t4); printf("%d\n", TT<int>::g); t3++; }
