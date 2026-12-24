struct A { int x; }; class D : A { public: int y; }; int main() { D d; A a{d}; }
// error: cannot cast to its private base class
