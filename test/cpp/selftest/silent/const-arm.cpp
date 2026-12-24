// cpp-span-assign-1224: a constant member that a conditional or a comma may name is no odr-use when the whole is read as a value, so that
// B::m, never defined, is not asked for (a link error before); a reference to a conditional's lvalue stays one
extern "C" int printf(const char *, ...);
struct B { static const int m = 4; static const char ch = 'x'; static const bool t = true; int v; };
int nn = 3, zz = 0; long ll = 9;
int side() { printf("s"); return 1; }
int main() { int k = 7; const int c = 2; B b{5}; int r1 = nn ? (zz ? k : B::m) : k; int r2 = (side(), zz ? k : B::m); int r3 = (nn > 2 ? B::m : b.v) + (nn > 5 ? B::m : b.v); bool q = zz ? q : B::t; char h = nn ? B::ch : *"a";
 (nn ? k : zz) = 8; int &ref = zz ? k : nn; ref = 6; long w = nn ? (long)B::m : ll; int s = 0; for (int i = 0; i < 3; i++) s += i == 1 ? B::m : i; switch (zz ? k : B::m) { case 4: s += 100; } const int *p = nn ? &k : &c; if (zz ? k : B::m) s += 1000; s += zz ? throw 1 : B::m; s += b.m + (nn ? b.m : k);
 printf("%d %d %d %d %c %d %d %ld %d %d\n", r1, r2, r3, q, h, k, nn, w, s, *p); }
