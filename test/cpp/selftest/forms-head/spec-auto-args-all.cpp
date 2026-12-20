// std: gnu++20
// queue 872: explicit specializations of class, variable and function templates
// text: {:TemplateArgument 1, :template 1}
template<auto v> struct I { static constexpr int n = 0; };
template<> struct I<true> { static constexpr int n = 1; };
template<> struct I<'a'> { static constexpr int n = 2; };
template<> struct I<3L> { static constexpr int n = 3; };
template<auto v> constexpr int V = 0;
template<> constexpr int V<true> = 1;
template<auto v> int f() { return 0; }
template<> int f<'a'>() { return 1; }
template<bool... b> struct J { static constexpr int n = 0; };
template<> struct J<true, false> { static constexpr int n = 1; };
template<template<class> class T> struct M {};
template<class> struct Q {};
template<> struct M<Q> {};
int main() { return (I<true>::n != 1) + 2 * (I<'a'>::n != 2) + 4 * (I<3L>::n != 3) + 8 * (V<true> != 1) + 16 * (f<'a'>() != 1) + 32 * (J<true, false>::n != 1); }
