// cpp-packed-ref-1224: a packed member of an xvalue (std::move's) and of a const object:
// a99929's g6.cpp (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, -O0 and -O2 alike), run: what g++ prints, each
// reference to a packed field of `packed, aligned(4)` a temporary of its value, which the code generator lays out; clang++ 23
// binds the field itself, and main's code generator did so in silence
extern "C" int printf(const char *, ...); namespace std { template <class T> struct rr { using type = T; }; template <class T> struct rr<T &> { using type = T; }; template <class T> constexpr typename rr<T>::type &&move(T &&t) noexcept { return static_cast<typename rr<T>::type &&>(t); } }
struct A { char c; int i __attribute__((packed, aligned(4))); };
int f(int &&r, A &a) { a.i = 9; return r; }
int main() { A a{1, 2}; printf("%d\n", f(std::move(a).i, a)); int &&r = std::move(a).i; a.i = 3; printf("%d\n", r); const auto &q = std::move(a).i; a.i = 4; printf("%d\n", q); auto &&z = (std::move(a)).i; a.i = 5; printf("%d\n", z);
  const int &p = static_cast<const A &>(a).i; a.i = 6; printf("%d\n", p); const A &ca = a; const int &pc = ca.i; a.i = 7; printf("%d\n", pc); auto &rc = ca.i; a.i = 8; printf("%d\n", rc); return 0; }
