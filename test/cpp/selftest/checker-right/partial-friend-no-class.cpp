// `friend F;` of a type that is no class befriends nothing, not a class template of that name either ([class.friend]/3)
template <class...> using vt = void; template <class T> T &&dv();
typedef int has;
namespace n { template <class T, class = void> struct has { static constexpr int v = 0; }; template <class T> struct has<T, vt<decltype(dv<T>().p)>> { static constexpr int v = 1; }; }
class A { friend has; int p; };
template <class has> class G { friend has; int p; };
struct S { int p; };
static_assert(n::has<A>::v == 0 && n::has<G<int>>::v == 0 && n::has<S>::v == 1);
int main() {}
