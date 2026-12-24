// cpp-diff-3-1223: explicit specializations of `template <auto V>` for literals with suffixes, in another base, and casts: found by the text written
// as well as by the one clang prints (a32a's q3/ak2, ak5, ak6).
extern "C" int printf(const char *, ...);
template <auto V> struct K { static constexpr int k = 0; };
template <> struct K<5l> { static constexpr int k = 1; }; template <> struct K<5u> { static constexpr int k = 2; };
template <> struct K<5ull> { static constexpr int k = 3; }; template <> struct K<0xAlu> { static constexpr int k = 4; };
template <> struct K<1.5f> { static constexpr int k = 5; }; template <> struct K<1.5L> { static constexpr int k = 6; };
template <> struct K<-7l> { static constexpr int k = 7; }; template <> struct K<(5l + 3)> { static constexpr int k = 8; };
template <> struct K<1'0ll> { static constexpr int k = 9; }; template <> struct K<'l'> { static constexpr int k = 10; };
template <auto V> int f() { return 0; } template <> int f<5l>() { return 1; } template <> int f<5>() { return 2; }
template <auto V> constexpr int v = 0; template <> constexpr int v<5u> = 1;
template <> struct K<unsigned(3)> { static constexpr int k = 11; };
template <> struct K<(long unsigned)11> { static constexpr int k = 12; };
template <class T, auto V> struct D { static constexpr int k = 0; };
template <class T> struct D<T, 4l> { static constexpr int k = sizeof(T); };
int main() {
  printf("%d %d %d %d %d\n", K<5l>::k, K<5u>::k, K<5ull>::k, K<10ul>::k, K<5>::k);
  printf("%d %d %d %d %d %d %d\n", K<1.5f>::k, K<1.5L>::k, K<-7L>::k, K<8L>::k, K<10ll>::k, K<'l'>::k, K<'L'>::k);
  printf("%d %d\n", K<3u>::k, K<11ul>::k);
  printf("%d %d %d %d %d\n", f<5L>(), f<5>(), f<5u>(), v<5U>, v<5>);
  printf("%d %d %d\n", D<char, 4L>::k, D<char, 5L>::k, K<1.5>::k); }
