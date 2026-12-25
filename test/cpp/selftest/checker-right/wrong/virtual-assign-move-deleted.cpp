struct D; struct B { virtual B &operator=(D &&) { return *this; } B &operator=(const B &) = default; }; struct N { N &operator=(const N &) { return *this; } N &operator=(N &&) = delete; }; struct D : B { N n; }; int main() { D d; }
// error: deleted function 'D::operator=' overriding non-deleted function
