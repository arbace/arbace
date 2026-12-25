extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; template <bool B, class A, class C> struct Sel { typedef A t; }; template <class A, class C> struct Sel<false, A, C> { typedef C t; };
struct Q { Q(); Q(Q &&); }; template <class T> typename Sel<noexcept(T(dv<T>())), T &&, const T &>::t mvif(T &t) noexcept { return static_cast<T &&>(t); } template <class T> Sel<noexcept(T(dv<T>())), int, long> plain(T) { return {}; } template <class T> auto tr(T) noexcept -> Sel<noexcept(T(dv<T>())), int, long> { return {}; }
int main() { int i = 1; Q *q = 0; printf("%d%d%d%d\n", noexcept(mvif(i)), noexcept(mvif(*q)), noexcept(plain(1)), noexcept(tr(1))); }
