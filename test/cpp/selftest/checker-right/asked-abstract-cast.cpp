struct Ab { virtual void f() = 0; }; template<class T> concept C = requires(T &a) { static_cast<T>(a); }; int main() { return C<Ab>; }
