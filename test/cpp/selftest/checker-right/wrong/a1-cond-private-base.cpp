// cpp-checker-cond-1224 (review, a32a's c6-private-base): a private base ([class.access.base]/4)
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; class X : B { }; int main() { X z; B a; B r = b ? z : a; return 0; }
// error: an inaccessible base of 'X'
