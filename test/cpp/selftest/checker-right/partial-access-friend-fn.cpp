// A partial specialization's substitution naming a private member type ([temp.spec.partial.match]/2 with [temp.deduct.general]/8): a friend
// function of the class template's name grants the class template nothing ([class.friend]/2), so has<B> does not match, as has<C>
struct B { private: using X = int; friend int has(int); };
struct C { private: using X = int; friend int other(int); };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<B>::v == 0 && has<C>::v == 0, "");
int main() { return has<B>::v; }
