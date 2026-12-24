template <class... Ts, class T> int cnt() { return sizeof...(Ts); } int main() { return cnt<int, long>(); } // error: no matching function
