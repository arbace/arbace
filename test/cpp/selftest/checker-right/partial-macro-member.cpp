// A member of a partial specialization defined outside it, its qualifier written with a macro (vector.tcc's hash<_GLIBCXX_STD_C::vector<bool,
// _Alloc>>::operator()): the partial specialization's own member ([temp.spec.partial.member]), not given to the primary template's instances
namespace N { template <class T, class A = int> struct Ve { typedef T vt; }; template <class A> struct Ve<bool, A> { typedef typename A::type BA; }; }
#define NSM N::
template <class T> struct H { int f(); }; template <class T> int H<T>::f() { return 1; }
template <class A> struct H<NSM Ve<bool, A>> { int f(); };
template <class A> int H<NSM Ve<bool, A>>::f() { typename NSM Ve<bool, A>::BA b{}; return 2 + b; }
struct K { typedef int type; };
int main() { return H<N::Ve<int>>().f() + H<N::Ve<bool, K>>().f(); }
