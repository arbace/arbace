// std: gnu++20
// queue 872: explicit specializations and a scoped enumeration defined outside its class template
// text: {}
// (enum-header-1222: since 855, after-tag 163, the two enumerations defined outside R are forms, (cpp/template [...] (cpp/enum ...)); 872 had them texts)
template <class T, bool B> struct P { static const int v = 1; };
template <> struct P<int, true> { static const int v = 2; };
template <> struct P<char, false> { static const int v = 3; };
template <class T> struct R { enum class K : T; enum L : int; };
template <class T> enum class R<T>::K : T { x = 7 };
template <class T> enum R<T>::L : int { y = 8 };
int main () { return (P<int, true>::v != 2) + 2 * (P<char, false>::v != 3) + 4 * ((int) R<int>::K::x != 7) + 8 * (R<int>::y != 8); }
