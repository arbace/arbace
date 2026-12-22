// std: gnu++20
// queue 872: an empty braced list, where the class has a default and an initializer-list constructor
namespace std
{
template <class E> struct initializer_list
{
    const E *b;
    __SIZE_TYPE__ n;
};
}
struct E { int v = 0; E () = default; E (std::initializer_list<int>) { v = 1; } };
struct B { E e; int n = 0; B () = default; };
E a {};
E g () { return E {}; }
int f (E e) { return e.v; }
int main () { E b {}; E c = {}; E *p = new E {}; B d {}; return a.v + g ().v + b.v + c.v + f ({}) + f (E {}) + p->v + d.e.v; }
