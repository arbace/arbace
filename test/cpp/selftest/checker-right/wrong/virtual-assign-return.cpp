struct D; struct B { virtual int operator=(const D &) { return 1; } B &operator=(const B &) = default; }; struct D : B { int n; }; int main() { D d; }
// error: conflicting return type specified for 'D::operator='
