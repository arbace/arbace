template <class... Ts, class T> int cnt(T &&r) { return sizeof...(Ts); } int main() { return cnt<int, 3>(1); } // error: no matching function
