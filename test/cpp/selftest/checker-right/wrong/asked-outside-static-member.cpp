// cpp-concepts-back-1225: an error outside the immediate context of a question is the program's, no answer "no" ([temp.deduct.general]/8-9): an instantiated static member's initializer
template <class T> struct Error { static constexpr auto value = T::value; }; struct A { A(const A &); }; template <class T> struct B { template <class U> operator U() requires Error<T>::value; }; template <class T> concept C = requires(B<T> b) { A(b); }; static_assert(!C<int>); int main() {}
// error: is not a class
