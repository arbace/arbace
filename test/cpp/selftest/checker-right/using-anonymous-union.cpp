struct Ap { union { int r; float g; }; }; struct Aq : private Ap { using Ap::r; }; int f() { Aq aq; aq.r = 3; return aq.r; }
int main() { }
