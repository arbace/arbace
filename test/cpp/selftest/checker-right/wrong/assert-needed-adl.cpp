template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
void g(Never<int> *) {} Never<int> *q; int main() { g(q); }
// error: static assertion failed
