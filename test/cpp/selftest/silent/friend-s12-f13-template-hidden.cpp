// A friend defined in a class template, one per specialization ([temp.friend]/4): H<int>'s friend asks H<int>'s member (yes) and
// H<char>'s (no: it is no friend of H<char>).
// expected: 1 0
extern "C" int printf(const char *, ...);
template <class U> struct H { private: int p = 1; public:
  template <class V> friend constexpr bool cross(H h, V v) { return requires { v.p; }; } };
template <class U> struct K { private: int p = 1; public: template <class V> friend constexpr bool own(K k, V) { return requires { k.p; }; } };
constexpr int out[] = {own(K<int>{}, 0), cross(H<int>{}, H<char>{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
