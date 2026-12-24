// cpp-requires-1224: a growing std::vector moves what is nothrow move constructible and copies the rest: a struct around a throwing
// move is of the second kind, its implicit move constructor potentially-throwing.
#include <vector>
extern "C" int printf(const char *, ...);
int cp, mv; struct Q { Q() {} Q(const Q &) { cp++; } Q(Q &&) { mv++; } }; struct N { N() {} N(const N &) { cp++; } N(N &&) noexcept { mv++; } };
struct HQ { Q q; }; struct HN { N n; int i; }; struct DN { N n; DN() = default; DN(const DN &) = default; DN(DN &&) = default; }; struct EN { N n; EN() {} EN(const EN &) = default; EN(EN &&) noexcept(noexcept(N(static_cast<N &&>(z())))) {} static N z() noexcept; };
template <class T> void r(const char *n) { cp = mv = 0; std::vector<T> v; v.reserve(2); v.resize(2); cp = mv = 0; v.reserve(8); printf("%s copies %d moves %d\n", n, cp, mv); }
int main() { r<Q>("Q"); r<N>("N"); r<HQ>("HQ"); r<HN>("HN"); r<DN>("DN"); }
