// an instantiation-dependent noexcept-specifier of a function type in a signature mangles as `DO <expression> E` (the Itanium
// C++ ABI, <exception-spec>): k<true>'s parameter `void (*)() noexcept(B)`; an entity's own noexcept(noexcept(T())) never in its
// name. As g++ 15.2's symbols; prints 1 0 1
#include <cstdio>
template <bool B> int k(void (*)() noexcept(B)) { return B; }
template <class T> int h(T) noexcept(noexcept(T())) { return 1; }
void fx() noexcept {}
void gx() {}
int main() { std::printf("%d %d %d\n", k<true>(fx), k<false>(gx), h(1)); }
