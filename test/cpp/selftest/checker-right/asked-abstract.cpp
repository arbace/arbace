struct Ab { virtual int f() = 0; }; template <class A> constexpr bool q = requires(A &a) { (A)a; }; int f() { return q<Ab>; }
int main() { }
