struct A { int x; }; struct B { int x; }; int main() { B b{1}; A a{b}; }
// error: no viable conversion
