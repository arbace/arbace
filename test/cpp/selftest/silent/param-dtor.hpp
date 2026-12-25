extern "C" int printf(const char *, ...);
struct Nd { int c; ~Nd() { printf("~%d ", c); } }; int f(Nd b);
struct Nd1 { int c; ~Nd1() { printf("~1:%d ", c); } }; struct K { int m(Nd1 a, int); };
struct Nd2 { int c; ~Nd2() { printf("~2:%d ", c); } }; int g(Nd2 b);
struct Nd3 { int c; ~Nd3() { printf("~3:%d ", c); } }; template <class T> int h(Nd3 b) { return b.c; }
struct Q { int c; ~Q() { printf("~Q%d ", c); } }; struct Nd4 { Q q; };
