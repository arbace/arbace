// std: gnu++20
// queue 872: explicit specializations of a template <auto>
template <auto V> struct I { static constexpr int n = 0; };
template <> struct I<true> { static constexpr int n = 1; };
template <> struct I<'a'> { static constexpr int n = 2; };
template <> struct I<3L> { static constexpr int n = 4; };
template <> struct I<7u> { static constexpr int n = 8; };
template <> struct I<5> { static constexpr int n = 16; };
enum Col { red, green };
template <> struct I<green> { static constexpr int n = 32; };
int main () { return (I<true>::n + I<'a'>::n + I<3L>::n + I<7u>::n + I<5>::n + I<green>::n) - 63; }
