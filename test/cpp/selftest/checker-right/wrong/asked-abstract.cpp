struct A { virtual void f() = 0; }; template <class T> concept C = requires(T &a) { static_cast<T>(a); }; static_assert(!C<A>); int main() { A a; }
// error: cannot declare variable 'a' to be of abstract type
