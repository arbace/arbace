template<class T> struct D { struct I; }; template<class T> struct D<T *> { struct I { int h(); }; }; template<class T> int D<T *>::I::h() { return 0; } int main() { return D<int *>::I().h(); }
