// cpp-vector-order-1225 (acd00's reading): a growing vector relocates what is nothrow constructible one by one, moved and destroyed: the order of the
// destructors was another, libstdc++'s __is_nothrow_new_constructible_impl dropped and the noexcept that asks for it false
#include <vector>
extern "C" int printf(const char *, ...);
struct S { int k; S(int k) : k(k) {} S(S &&o) noexcept : k(o.k) { printf("move %d\n", k); o.k = -k; } ~S() { printf("~%d\n", k); } };
int main() { std::vector<S> v; for (int i = 1; i < 4; i++) v.emplace_back(i); printf("%zu\n", v.size()); }
