template <class... Ts, class T> int cnt(T &&r) { return sizeof...(Ts); } struct St { int g() { return cnt<int, long>(*this); } };
int main() { }
