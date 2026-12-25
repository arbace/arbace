// cpp-concepts-back-1225: beside wrong/asked-outside-*: the same questions with the error in the immediate context, the answer "no"; and right bodies asked
template <class T> concept HasValue = requires { T::value; }; template <class T> concept Calls = requires(T t) { [](auto x) { return x; }(t); [t] { return t; }(); };
template <class T> struct Holds { static constexpr auto value = sizeof(T); }; struct A { A(const A &); }; template <class T> struct B { template <class U> operator U() requires (Holds<T>::value > 100); };
template <class T> concept C = requires(B<T> b) { A(b); }; template <class T> concept Fooable = requires(T t) { foo(t); }; template <class T> concept Both = Fooable<T> && Fooable<T>;
static_assert(!HasValue<int> && HasValue<Holds<int>> && Calls<int> && !C<int> && !Both<int>); template <HasValue T> int f() { return 1; } template <class T> int f() { return 2; }
int main() { return f<int>() - 2 + f<Holds<char>>() - 1; }
