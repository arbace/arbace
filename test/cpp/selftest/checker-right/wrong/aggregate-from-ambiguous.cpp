struct A { int x; }; struct B : A {}; struct C : A {}; struct D : B, C {}; int main() { D d{}; A a{d}; return a.x; }
// error: ambiguous conversion from derived class
