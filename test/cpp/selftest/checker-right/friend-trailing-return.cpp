template <class T> class Box { T v; public: Box(T t) : v(t) {} template <class U> friend auto get(const Box<U> &o) -> decltype(o.v); }; template <class U> auto get(const Box<U> &o) -> decltype(o.v) { return o.v; } int f() { Box<int> b(3); return get(b); }
int main() { }
