// std: gnu++20
// enum-header-1222 (its review's L1): a member enumeration defined outside its class template after `__extension__`: its extent from its
// header (:_tbegin), so the header is printed once; the `__extension__` still a text of its own (header-begin stops at it, SPEC §8.3)
// text: {:unaccounted 1, :unplaced 1}
template <class T> struct A { enum E : T; };
__extension__ template <class T> enum A<T>::E : T { e };
int main () { return (int) A<int>::e; }
