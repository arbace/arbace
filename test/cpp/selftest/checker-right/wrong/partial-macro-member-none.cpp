namespace N { template <class T, class A = int> struct Ve { typedef T vt; }; template <class A> struct Ve<bool, A> { typedef typename A::type BA; }; }
#define NSM N::
template <class T> struct H { int f(); }; template <class T> int H<T>::f() { return 1; }
template <class A> struct H<NSM Ve<bool, A>> { int f(); };
template <class A> int H<NSM Ve<bool, A>>::f() { typename NSM Ve<bool, A>::BA b{}; return 2 + b; }
int main() { return H<N::Ve<bool, int>>().f(); } // error: is not a class
