// a redeclaration's exception specification must be the first one's ([except.spec]/5): `void f(); void f() noexcept;` is
// ill-formed outside a system header, extern "C" alike; `throw()` is `noexcept` ([except.spec]/2), so g's two agree. g++ 15.2's
// "declaration of 'void f() noexcept' has a different exception specifier" for f and e, none for g: refused
void g() throw();
void g() noexcept {}
void f();
void f() noexcept {}
extern "C" void e();
extern "C" void e() noexcept {}
int main() { f(); g(); e(); return 0; }
