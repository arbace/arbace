// the mark of a noexcept-specifier with an operand: noexcept(true), (false), a constant, a template's B, a member alias; by [except.spec]: 1 0 1 1 0 1
#include <cstdio>
void fx() noexcept {}
void (*ft)() noexcept(true) = fx;
void (*ff)() noexcept(false) = fx;
void (*fs)() noexcept(sizeof(int) == 4) = fx;
template <bool B> using FB = void (*)() noexcept(B);
FB<true> fbt = fx;
FB<false> fbf = fx;
template <class T> struct H { using type = void (*)() noexcept; };
H<int>::type ht = fx;
int main() {
  std::printf("%d %d %d %d %d %d\n", (int)noexcept(ft()), (int)noexcept(ff()), (int)noexcept(fs()), (int)noexcept(fbt()), (int)noexcept(fbf()), (int)noexcept(ht()));
}
