// A friend class names a specialization and needs no definition of it, [temp.inst]/2: has<A> is chosen where it is used, A complete.
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
class A { friend struct has<A>; public: typedef int X; };
template <class T> class B { friend struct has<B>; public: typedef T X; };
static_assert(has<A>::v == 1 && has<B<int>>::v == 1);
int main() { return has<A>::v + has<B<int>>::v - 2; }
