template <class... Ts, class T> int cnt(T &&r) { return sizeof...(Ts); } template <class... T> struct St { int g() { return cnt<T...>(*this); } }; int f() { return St<int, long>().g(); }
int main() { }
