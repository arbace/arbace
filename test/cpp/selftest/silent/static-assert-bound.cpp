// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T, int N> struct Arr { T d[N]; template <int I> T &get() { static_assert(I < N); return d[I]; } }; int main() { Arr<int, 3> a{}; return a.get<3>(); }
