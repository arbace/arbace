template <class T> concept Small = sizeof(T) < 4; template <class... F> struct over : F... { using F::operator()...; }; template <class... F> over(F...) -> over<F...>; int f() { over o{[](Small auto... x) { return 1; }, [](auto... x) { return 2; }}; return o('a', 'b'); }
int main() { }
