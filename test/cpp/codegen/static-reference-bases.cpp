// cpp-loud-1224: a reference bound to a base part of a temporary, polymorphic too, constant before the program starts ([basic.start.static]/2)
extern "C" int printf(const char *, ...);
struct Ab { int m = 3; virtual int q() const { return 1; } }; struct Z { int z = 4; int w = 6; }; struct Ac : Z, Ab { int q() const { return 2 + m; } }; struct Pl : Z { int p = 5; }; struct Vi : virtual Z { int v = 8; };
extern const Ab &ra; extern Ab &&rb; extern const Z &rc; extern const Z &rd; int e = ra.q() + rb.m, f = rc.w, g = rd.z;
const Ab &ra = Ac(); Ab &&rb = Ac(); const Z &rc = Ac(); const Z &rd = Pl{{7, 8}, 9}; const Z &rv = Vi(); int l() { static const Ab &s = Ac(); return s.q(); }
int main() { printf("%d %d %d %d %d\n", e, f, g, rv.w, l()); }
