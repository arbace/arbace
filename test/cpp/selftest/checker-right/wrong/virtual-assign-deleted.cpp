struct D; struct B { virtual B &operator=(const D &); }; struct N { N &operator=(const N &) = delete; }; struct D : B { N n; }; int main() { }
// error: deleted function 'D::operator=' overriding non-deleted function
