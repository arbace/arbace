// cpp-checker-cond-1224 (review, a32a's c12-both-derived-pointer): two classes, to B * and D *: the composite pointer type B *
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; D g; struct C { operator B *() { return &g; } }; struct E { operator D *() { return &g; } }; int main() { C c; E e; g.v = 6; return (b ? c : e)->v; }
