// a friend class template `has` of A: its partial specialization's substitution sees A's private X, has<A> matches (main's g++ and clang++)
template <class, class> struct has;
struct A { private: using X = int; template <class, class> friend struct has; };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<A>::v == 1, "");
int main() {}
