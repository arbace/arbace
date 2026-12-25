// atoms: 17 -- as unfinished.cpp, of a type whose template argument is a member class never defined, std::span's
// __normal_iterator<pointer, __iter_tag> (cpp-slow-1225).
template <class T> concept C0 = requires(T a) { f(a); };
template <class T> concept C1 = C0<T> && C0<T>; template <class T> concept C2 = C1<T> && C1<T>;
template <class T> concept C3 = C2<T> && C2<T>; template <class T> concept C4 = C3<T> && C3<T>;
template <class T> concept C5 = C4<T> && C4<T>; template <class T> concept C6 = C5<T> && C5<T>;
template <class T> concept C7 = C6<T> && C6<T>; template <class T> concept C8 = C7<T> && C7<T>;
template <class T> struct It { };
template <class T> void f(It<T>) { }
template <class T> struct S { struct tag; static constexpr bool a = C8<It<tag>>, b = C8<It<tag>>; };
int main() { return S<int>::a && S<int>::b ? 0 : 1; }
