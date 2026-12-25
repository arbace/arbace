// a friend FUNCTION of the template's name, in another namespace: it grants the class template nothing ([class.friend]/2)
namespace n { struct B { private: using X = int; friend int has(int); }; struct C { private: using X = int; friend int other(int); }; }
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<n::B>::v == 1 && has<n::C>::v == 0, ""); // error: static assertion failed
