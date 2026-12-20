// std: gnu++20
// queue 872: explicit specializations for a bool or char parameter
template<class T, bool B> struct P { static constexpr int v = 0; };
template<> struct P<int, true> { static constexpr int v = 1; };
template<class T> struct P<T*, true> { static constexpr int v = 2; };
template<> struct P<int, false> { static constexpr int v = 3; };
template<bool B> int f() { return B; }
template<> int f<true>() { return 7; }
template struct P<long, true>;
int main() { return P<int, true>::v - 1 + f<true>() - 7; }
