struct A { int x; }; struct B : A {}; struct C : virtual A {}; struct F : virtual A {}; struct D : C, F {}; int main() { D d{}; A a{d}; B b{}; A c{b}; return a.x + c.x; }
