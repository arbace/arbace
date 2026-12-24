// cpp-goto-1224: and past an array of a class whose member has a constructor
struct C { int a; C() : a(3) {} }; struct M { C c; }; int main() { goto L; M m[2]; L: return m[1].c.a; }
