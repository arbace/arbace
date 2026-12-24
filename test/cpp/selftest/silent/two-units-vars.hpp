extern "C" int printf(const char *, ...);
inline int say(const char *s, int x) { printf("%s %d\n", s, x); return x; }
struct G { int k; G(int i) : k(i) { printf("make %d\n", i); } ~G() { printf("drop %d\n", k); } };
inline G once{100}; struct R { static inline G m{101}; static inline int n = say("n", 102); }; static G each{103}; inline int cnt = 0; inline thread_local int tl = say("tl", ++cnt); inline thread_local int tm = say("tm", ++cnt);
template <class T> inline int vt = say("vt", 1); template <> inline int vt<int> = say("vt", 2); namespace { inline G anon{104}; }
struct CG { int k; constexpr CG(int i) : k(i) {} ~CG() { printf("cdrop %d\n", k); } }; inline int five() { return 5; } struct H { int k; H(int i) : k(i + five()) {} ~H() { printf("hdrop %d\n", k); } }; template <class T> struct T1 { static inline H g{100}; static inline CG c{106}; }; inline int used() { return T1<int>::g.k + T1<int>::c.k; }
