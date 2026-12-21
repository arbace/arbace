// std: gnu++23
// after-tag 222/233 (clang's libcxx_valarray_hack.cpp): an explicit instantiation of a constructor or a destructor has no declared
// type, and the converter read the qualified name as a return type and left the declaration without a name (the printer's "a name:
// nil"); it is the member's declaration, ^:cpp/declare (cpp/ctor C::C [params]) or (cpp/dtor C::C), under cpp/instantiate
template <typename T>
struct V {
  V(int) {}
  V(int x, T y) noexcept {}
  ~V() {}
};
namespace N {
template <typename T>
struct W {
  W() {}
};
}
template V<long>::V(int);
template V<long>::V(int x, long y) noexcept;
template V<long>::~V();
extern template V<int>::V(int);
extern template V<int>::~V();
extern template N::W<int>::W();
int main() { V<long> v(1); return 0; }
