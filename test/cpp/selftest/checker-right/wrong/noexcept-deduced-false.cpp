struct T { T() { } }; template <class U> int g(U) noexcept(noexcept(U())) { return 1; } int (*q)(T) noexcept = &g<T>; int main() { } // error: cannot convert
