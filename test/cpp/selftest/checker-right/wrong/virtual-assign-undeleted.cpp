struct D; struct B { virtual B &operator=(const D &) = delete; B &operator=(const B &) = default; }; struct D : B { int n; }; int main() { D d; }
// error: non-deleted function 'D::operator=' overriding deleted function
