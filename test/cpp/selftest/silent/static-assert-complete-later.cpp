// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> concept Complete = requires { sizeof(T); }; struct A; struct M { static_assert(Complete<A>, "A"); int x; }; struct A { int i; }; int main() { return M{0}.x; }
