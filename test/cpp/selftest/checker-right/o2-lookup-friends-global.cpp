// a friend named by `::`, the global namespace's function: it declares none in the class's namespace, neither a second one its arguments find nor one that the namespace's own of that signature contradicts
namespace n { struct E; } int g(n::E *); long h(n::E &);
namespace n { char h(E &); struct E { friend int ::g(E *); friend int (::g)(E *); friend long ::/* global */h(E &); friend char h(E &); }; }
template <class T> auto ag(int) -> decltype(g((T *)nullptr)); template <class T> char ag(...);
static_assert(sizeof(ag<n::E>(0)) == sizeof(int)); static_assert(sizeof(ag<int>(0)) == 1);
int g(n::E *) { return 1; } long h(n::E &) { return 2; }
int main() { n::E e; return g(&e) + (int)sizeof(n::h(e)) - 2; }
