struct B { virtual operator int() final; }; struct D : B { operator int(); }; int main() { }
// error: virtual function 'operator int' overriding final function
