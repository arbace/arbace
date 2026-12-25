struct D; struct B { virtual B &operator=(const D &) final { return *this; } B &operator=(const B &) = default; }; struct D : B { int n; }; int main() { D d; }
// error: virtual function 'D::operator=' overriding final function
