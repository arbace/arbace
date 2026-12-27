// atoms: 34 -- a concept asked of a type while a class associated with it is being defined, `S` of It<S>: each concept-id is an atom, asked once,
// the two in C1 to C8, 17 in all, and kept until the class changes. The declaration of `a` changes it, so `b` asks them again: 17 twice,
// 3064 before (cpp-slow-1225).
template <class T> concept C0 = requires(T a) { f(a); };
template <class T> concept C1 = C0<T> && C0<T>; template <class T> concept C2 = C1<T> && C1<T>;
template <class T> concept C3 = C2<T> && C2<T>; template <class T> concept C4 = C3<T> && C3<T>;
template <class T> concept C5 = C4<T> && C4<T>; template <class T> concept C6 = C5<T> && C5<T>;
template <class T> concept C7 = C6<T> && C6<T>; template <class T> concept C8 = C7<T> && C7<T>;
template <class T> struct It { };
template <class T> void f(It<T>) { }
struct S { static constexpr bool a = C8<It<S>>, b = C8<It<S>>; };
int main() { return S::a && S::b ? 0 : 1; }
