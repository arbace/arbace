extern "C" int printf(const char *, ...);
template <int N> struct Rec { static void r() noexcept(noexcept(Rec<N - 1>::r())) {} }; template <> struct Rec<0> { static void r() noexcept {} };
int main() { printf("%d\n", noexcept(Rec<3>::r())); }
