// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> concept Has = requires(T t) { t.zz(); }; struct A { int i; }; static_assert(Has<A>); int main() { return 0; }
