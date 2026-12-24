// a concept's satisfaction first computed inside a lambda-declarator's noexcept operand is no part of the operand (review
// N2e): NX<int>, cached while l4's operand is judged, as NX<long>; by [expr.unary.noexcept] and [temp.constr.atomic]: 1 1 | 1
#include <cstdio>
void fx() noexcept {}
void (*fp)() noexcept = fx;
template <class T> concept NX = noexcept((fp(), T())) && sizeof(T) > 0;
int main() {
  auto l4 = []() noexcept(NX<int> || !NX<int>) {};
  std::printf("%d %d | %d\n", (int)NX<int>, (int)NX<long>, (int)noexcept(l4()));
}
