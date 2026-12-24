// cpp-atom-memo-1224: hdr-iterator-concepts.cpp's questions in the opposite order: the answers must agree
#include <iterator>
#include <string>
extern "C" int printf(const char *, ...);
struct H { using value_type = char; using difference_type = long; using iterator_concept = std::contiguous_iterator_tag; using element_type = char; using pointer = char *; using reference = char &; char *p;
  char &operator*() const { return *p; } char *operator->() const { return p; } char &operator[](long i) const { return p[i]; } H &operator++() { ++p; return *this; } H operator++(int) { return H{p++}; }
  H &operator--() { --p; return *this; } H operator--(int) { return H{p--}; } H &operator+=(long n) { p += n; return *this; } H &operator-=(long n) { p -= n; return *this; }
  friend H operator+(H a, long n) { return H{a.p + n}; } friend H operator+(long n, H a) { return H{a.p + n}; } friend H operator-(H a, long n) { return H{a.p - n}; } friend long operator-(H a, H b) { return a.p - b.p; } auto operator<=>(const H &) const = default; };
template <> struct std::pointer_traits<H> { using element_type = char; using pointer = H; using difference_type = long; static char *to_address(H h) { return h.p; } };
using S = std::string::iterator;
int main() {
  constexpr bool h3 = std::contiguous_iterator<H>;
  constexpr bool h2 = std::random_access_iterator<H>;
  constexpr bool h1 = std::sized_sentinel_for<H, H>;
  constexpr bool s3 = std::contiguous_iterator<S>;
  constexpr bool s2 = std::random_access_iterator<S>;
  constexpr bool s1 = std::sized_sentinel_for<S, S>;
  printf("%d%d%d %d%d%d\n", s1, s2, s3, h1, h2, h3); }
