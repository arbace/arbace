template <class F> struct Fn; template <class R, class... A> struct Fn<R(A...)> { R (*p)(A...); }; int add3(int, int, int); int main() { Fn<int(int, int, int)> f; f.p = add3; }
