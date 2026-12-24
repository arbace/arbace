// A class template's static member array whose bound calls a constexpr function template, its specialization deduced from the constant
// arguments ([temp.deduct.call], [expr.const]): the member declared with its bound, `sizeof(A<int>::s)` its array's size (constant-tables.cpp)
template <class T> constexpr int sq(T t) { return t * t; } template <int N> struct H { static constexpr int v = N; };
template <class T, class... U> struct A { static int s[sq(2)][H<sq(2)>::v]; T b[sq(sizeof(T)) + sizeof...(U)]; };
template <class T, class... U> int A<T, U...>::s[sq(2)][H<sq(2)>::v];
template <class T> constexpr long tw(T a, T b) { return a + b; } constexpr int tw(int a, long b) { return 100; }
static_assert(sizeof(A<int>::s) == 64 && sizeof(A<char, int>) == 2 && sizeof(int[tw(1, 2)]) == 12 && sizeof(int[tw(1, 2L)]) == 400, "");
int main() { return sizeof(A<int>::s) / 64; }
